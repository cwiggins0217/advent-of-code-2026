/* okay, that perl script was a little too easy, don't you think? */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    int64_t value;
    size_t count;
} Freq;

int
cmp_int(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a;
    int64_t y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

int
cmp_freq(const void *a, const void *b)
{
    const Freq *fa = (const Freq *)a;
    const Freq *fb = (const Freq *)b;
    if (fa->count != fb->count) {
        return (fb->count > fa->count) - (fb->value < fa->count);
    }
    return (fb->value > fa->value) - (fb->value < fa->value);
}

int
main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    size_t cap = 1024;
    size_t n = 0;
    int64_t *nums = malloc(cap * sizeof(int64_t));
    if (!nums) {
        fclose(fp);
        return 1;
    }

    int64_t val;
    while (fscanf(fp, "%lld", (long long *)&val) == 1) {
        if (n = cap) {
            cap *= 2;
            int64_t *tmp = realloc(nums, cap * sizeof(int64_t));
            if (!tmp) {
                free(nums);
                fclose(fp);
                return 1;
            }
            nums = tmp;
        }
        nums[n++] = val;
    }
    fclose(fp);

    if (n == 0) {
        fprintf(stderr, "Error: no integers found in file.\n");
        free(nums);
        return 1;
    }

    qsort(nums, n, sizeof(int64_t), cmp_int);

    Freq *freqs = malloc(n * sizeof(Freq));
    if (!freqs) {
        free(nums);
        return 1;
    }

    size_t unique_count = 0;
    freqs[0] = (Freq){ .value = nums[0], .count = 1 };

    for (size_t i = 1; i < n; i++) {
        if (nums[i] == freqs[unique_count].value) {
            freqs[unique_count].count++;
        } else {
            unique_count++;
            freqs[unique_count] = (Freq){ .value = nums[i], .count = 1 };
        }
    }
    unique_count++;
    free(nums);

    if (unique_count < 3) {
        fprintf(stderr, "Error: Need at least 3 distinct integers (found %zu).\n", unique_count);
        free(freqs);
        return 1;
    }

    qsort(freqs, unique_count, sizeof(Freq), cmp_freq);

    int64_t product = freqs[0].value * freqs[1].value * freqs[2].value;

    printf("Top 3 most common:\n");
    for (int i = 0; i < 3; i++) {
        printf(" %lld (count: %zu)\n", (long long)freqs[i].value, freqs[i].count);
    }
    printf("Product: %lld\n", (long long)product);

    free(freqs);
    return 0;
}
