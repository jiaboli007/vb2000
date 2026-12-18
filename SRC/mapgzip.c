/* SPDX-License-Identifier: GPL-3.0-or-later
 * Streaming gzip reader for standalone Fortran MAP files. */
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

static gzFile map_file;
static char map_name[1024];
static unsigned char buffer[65536];
static size_t pos, end;

static void map_error(const char *message)
{
    fprintf(stderr, "gzip MAP file '%s': %s\n", map_name, message);
    fflush(stderr);
    exit(EXIT_FAILURE);
}

static int next_byte(void)
{
    if (pos == end) {
        int n = gzread(map_file, buffer, sizeof buffer);
        if (n <= 0) {
            int error;
            const char *message = gzerror(map_file, &error);
            if (n < 0 || (error != Z_OK && error != Z_STREAM_END))
                map_error(message);
            return EOF;
        }
        pos = 0;
        end = (size_t)n;
    }
    return buffer[pos++];
}

static int64_t read_integer(void)
{
    int c, negative = 0;
    uint64_t value = 0, limit;
    do { c = next_byte(); } while (c != EOF && isspace((unsigned char)c));
    if (c == '-' || c == '+') {
        negative = c == '-';
        c = next_byte();
    }
    if (c < '0' || c > '9') map_error("invalid or missing integer");
    limit = negative ? (uint64_t)INT64_MAX + 1 : (uint64_t)INT64_MAX;
    do {
        unsigned digit = (unsigned)(c - '0');
        if (value > (limit - digit) / 10) map_error("integer out of range");
        value = value * 10 + digit;
        c = next_byte();
    } while (c >= '0' && c <= '9');
    if (c != EOF) {
        if (!isspace((unsigned char)c)) map_error("invalid integer delimiter");
        --pos;
    }
    if (negative && value == (uint64_t)INT64_MAX + 1) return INT64_MIN;
    return negative ? -(int64_t)value : (int64_t)value;
}

static void end_record(void)
{
    int c;
    do { c = next_byte(); } while (c != EOF && c != '\n');
}

int map_gz_open(const char *name)
{
    FILE *probe;
    unsigned char magic[2];
    size_t n;
    if (strlen(name) >= sizeof map_name) {
        fprintf(stderr, "gzip MAP file path is too long\n");
        exit(EXIT_FAILURE);
    }
    strcpy(map_name, name);
    probe = fopen(name, "rb");
    if (!probe) {
        if (errno == ENOENT) return 1;
        map_error(strerror(errno));
    }
    n = fread(magic, 1, sizeof magic, probe);
    if (ferror(probe)) map_error("cannot read gzip header");
    if (fclose(probe) != 0) map_error("cannot close gzip header");
    if (n != sizeof magic || magic[0] != 0x1f || magic[1] != 0x8b)
        map_error("invalid gzip header");
    map_file = gzopen(name, "rb");
    if (!map_file) map_error("cannot open");
    if (gzbuffer(map_file, sizeof buffer) != 0)
        map_error("cannot allocate decompression buffer");
    pos = end = 0;
    return 0;
}

void map_gz_close(void)
{
    if (map_file && gzclose(map_file) != Z_OK) map_error("cannot close");
    map_file = NULL;
    pos = end = 0;
}

void map_gz_rewind(void)
{
    if (gzrewind(map_file) != 0) map_error("cannot rewind");
    pos = end = 0;
}

void map_gz_header(int64_t *values, int count)
{
    int i;
    for (i = 0; i < count; ++i) values[i] = read_integer();
    end_record();
}

void map_gz_data(int32_t *values, int64_t count)
{
    int64_t i, value;
    if (count < 0) map_error("negative MAP record count");
    for (i = 0; i < count; ++i) {
        value = read_integer();
        if (value < INT32_MIN || value > INT32_MAX)
            map_error("MAP data integer out of range");
        if (values) values[i] = (int32_t)value;
    }
    end_record();
}

void map_gz_finish(void)
{
    while (next_byte() != EOF) {}
}
