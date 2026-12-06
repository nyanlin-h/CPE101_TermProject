/*
 * File    : storage.c
 * Project : Spaced Repetition Knowledge Engine (SM-2) in C
 * Author  : Jack
 * Purpose : Save and load a Deck to/from a binary .dat file
 *           using fwrite/fread, with header + checksum validation
 *           and an automatic .bak backup.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "storage.h"

#define STORAGE_MAGIC     0x53524431u   /* "SRD1" */
#define STORAGE_VERSION   2u
#define STORAGE_MAX_CARDS 1000000       /* sanity limit when reading count */
#define PATH_MAX_LEN      1024

typedef struct {
    uint32_t magic;      /* identifies our file type */
    uint32_t version;    /* schema version, bump if Card changes */
    int32_t  count;      /* number of cards that follow */
    int32_t  next_id;    /* so new cards keep unique ids after reload */
    uint32_t checksum;   /* FNV-1a hash of all card bytes */
} DeckFileHeader;

/* ---------- helpers ---------- */

/* FNV-1a hash, updated piece by piece */
static uint32_t checksum_update(uint32_t h, const void *data, size_t len)
{
    const unsigned char *p = (const unsigned char *)data;
    size_t i;
    for (i = 0; i < len; i++) {
        h ^= p[i];
        h *= 16777619u;
    }
    return h;
}
#define CHECKSUM_START 2166136261u

/* Copy a card with all unused bytes zeroed, so the file never holds
 * leftover garbage after the strings and the checksum is stable. */
static void clean_copy(Card *dst, const Card *src)
{
    memset(dst, 0, sizeof *dst);
    dst->id = src->id;
    strncpy(dst->prompt, src->prompt, TEXT_LEN - 1);
    strncpy(dst->answer, src->answer, TEXT_LEN - 1);
    dst->repetitions = src->repetitions;
    dst->interval    = src->interval;
    dst->ease_factor = src->ease_factor;
    dst->due_day     = src->due_day;
    dst->lapses      = src->lapses;
    dst->reviews     = src->reviews;
}

/* Reject cards with impossible values (sign of a corrupted file). */
static int card_is_valid(const Card *c)
{
    if (c->id < 0) return 0;
    if (c->repetitions < 0 || c->interval < 0 || c->lapses < 0 || c->reviews < 0) return 0;
    if (!(c->ease_factor >= 1.3f - 1e-4f && c->ease_factor <= 100.0f)) return 0; /* also catches NaN */
    if (memchr(c->prompt, '\0', TEXT_LEN) == NULL) return 0; /* string must end inside the array */
    if (memchr(c->answer, '\0', TEXT_LEN) == NULL) return 0;
    return 1;
}

static int make_path(char *out, const char *path, const char *suffix)
{
    int n = snprintf(out, PATH_MAX_LEN, "%s%s", path, suffix);
    return (n > 0 && n < PATH_MAX_LEN) ? 0 : -1;
}

/* ---------- save ---------- */

int deck_save(const Deck *d, const char *path)
{
    char tmp_path[PATH_MAX_LEN], bak_path[PATH_MAX_LEN];
    DeckFileHeader hdr;
    FILE *fp;
    Card clean;
    int i;

    if (d == NULL || path == NULL || d->count < 0 || (d->count > 0 && d->cards == NULL))
        return STORAGE_ERR_ARGS;
    if (make_path(tmp_path, path, ".tmp") != 0 || make_path(bak_path, path, ".bak") != 0)
        return STORAGE_ERR_ARGS;

    /* 1. compute checksum over the cleaned cards */
    hdr.magic    = STORAGE_MAGIC;
    hdr.version  = STORAGE_VERSION;
    hdr.count    = d->count;
    hdr.next_id  = d->next_id;
    hdr.checksum = CHECKSUM_START;
    for (i = 0; i < d->count; i++) {
        clean_copy(&clean, &d->cards[i]);
        hdr.checksum = checksum_update(hdr.checksum, &clean, sizeof clean);
    }

    /* 2. write everything to path.tmp */
    fp = fopen(tmp_path, "wb");
    if (fp == NULL)
        return STORAGE_ERR_OPEN;

    if (fwrite(&hdr, sizeof hdr, 1, fp) != 1) {
        fclose(fp);
        remove(tmp_path);
        return STORAGE_ERR_IO;
    }
    for (i = 0; i < d->count; i++) {
        clean_copy(&clean, &d->cards[i]);
        if (fwrite(&clean, sizeof clean, 1, fp) != 1) {
            fclose(fp);
            remove(tmp_path);
            return STORAGE_ERR_IO;
        }
    }
    if (fflush(fp) != 0 || fclose(fp) != 0) {
        remove(tmp_path);
        return STORAGE_ERR_IO;
    }

    /* 3. keep the previous save as path.bak (ignore errors: first save has no old file) */
    remove(bak_path);
    rename(path, bak_path);

    /* 4. move the new file into place */
    if (rename(tmp_path, path) != 0) {
        rename(bak_path, path);   /* put the old save back */
        remove(tmp_path);
        return STORAGE_ERR_IO;
    }
    return STORAGE_OK;
}

/* ---------- load ---------- */

/* Read and validate one file. Only touches d if everything is valid. */
static int load_one(Deck *d, const char *path)
{
    DeckFileHeader hdr;
    FILE *fp;
    Card *cards = NULL;
    uint32_t sum = CHECKSUM_START;
    int i, alloc_count;

    fp = fopen(path, "rb");
    if (fp == NULL)
        return STORAGE_ERR_OPEN;

    if (fread(&hdr, sizeof hdr, 1, fp) != 1) {
        fclose(fp);
        return STORAGE_ERR_CORRUPT;            /* empty or truncated header */
    }
    if (hdr.magic != STORAGE_MAGIC || hdr.version != STORAGE_VERSION) {
        fclose(fp);
        return STORAGE_ERR_FORMAT;
    }
    if (hdr.count < 0 || hdr.count > STORAGE_MAX_CARDS || hdr.next_id < 0) {
        fclose(fp);
        return STORAGE_ERR_CORRUPT;
    }

    alloc_count = (hdr.count > 0) ? hdr.count : 1;   /* malloc(0) is unreliable */
    cards = malloc((size_t)alloc_count * sizeof *cards);
    if (cards == NULL) {
        fclose(fp);
        return STORAGE_ERR_MEMORY;
    }

    if (hdr.count > 0 && fread(cards, sizeof *cards, (size_t)hdr.count, fp) != (size_t)hdr.count) {
        free(cards);
        fclose(fp);
        return STORAGE_ERR_CORRUPT;            /* file shorter than it claims */
    }
    if (fgetc(fp) != EOF) {
        free(cards);
        fclose(fp);
        return STORAGE_ERR_CORRUPT;            /* extra junk at the end */
    }
    fclose(fp);

    for (i = 0; i < hdr.count; i++) {
        sum = checksum_update(sum, &cards[i], sizeof cards[i]);
        if (!card_is_valid(&cards[i])) {
            free(cards);
            return STORAGE_ERR_CORRUPT;
        }
    }
    if (sum != hdr.checksum) {
        free(cards);
        return STORAGE_ERR_CORRUPT;
    }

    /* Everything checks out: replace the deck's contents. */
    free(d->cards);
    d->cards    = cards;
    d->count    = hdr.count;
    d->capacity = alloc_count;
    d->next_id  = hdr.next_id;
    return STORAGE_OK;
}

int deck_load(Deck *d, const char *path)
{
    char bak_path[PATH_MAX_LEN];
    int rc;

    if (d == NULL || path == NULL)
        return STORAGE_ERR_ARGS;

    rc = load_one(d, path);
    if (rc == STORAGE_OK || rc == STORAGE_ERR_MEMORY)
        return rc;

    /* Main file missing or broken: fall back to the backup. */
    if (make_path(bak_path, path, ".bak") == 0 && load_one(d, bak_path) == STORAGE_OK) {
        fprintf(stderr, "warning: %s was unreadable, loaded backup %s instead\n", path, bak_path);
        return STORAGE_OK;
    }
    return rc;
}
