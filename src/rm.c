#include <stdio.h>

#include "platform.h"

typedef struct {
    double value;
    const char* unit;
} byte_size_t;

// Converts an amount of bytes into a more appropriate 
// unit of measurement dynamically based on its size
byte_size_t bytes_to_best_unit(uint64_t bytes) {
    // 1 TB = 1 000 GB = 1 000 000 MB = 1 000 000 000 KB = 1 000 000 000 000 B
    double b = (double)bytes;

    if (b >= 1e12) 
        return (byte_size_t) { .value = b / 1e12, .unit = "TB" };
    else if (b >= 1e9) 
        return (byte_size_t) { .value = b / 1e9, .unit = "GB" };
    else if (b >= 1e6) 
        return (byte_size_t) { .value = b / 1e6, .unit = "MB" };
    else if (b >= 1e3) 
        return (byte_size_t) { .value = b / 1e3, .unit = "KB" };
    else 
        return (byte_size_t) { .value = b, .unit = "B" };
}

void print_cpu_stats(cpu_stats_t stats) {
    printf("---------------CPU---------------\n");
    printf("CPU cores: %d\n", stats.core_count);
    for (int i = 0; i < stats.core_count; i++) {
        printf("cpu%-2d: %6.2f %%\n", i, stats.usage_percent[i]);
    }
    printf("Total: %6.2f %%\n", stats.total_usage_percent);
}

void print_ram_stats(memory_stats_t stats) {
    byte_size_t total = bytes_to_best_unit(stats.total_bytes);
    byte_size_t avail = bytes_to_best_unit(stats.available_bytes);
    byte_size_t used  = bytes_to_best_unit(stats.used_bytes);
    byte_size_t commit_total = bytes_to_best_unit(stats.commit_total_bytes);
    byte_size_t commit_limit = bytes_to_best_unit(stats.commit_limit_bytes);

    printf("---------------RAM---------------\n");
    printf("Total memory     : %6.2f %s\n", total.value, total.unit);
    printf("Available memory : %6.2f %s\n", avail.value, avail.unit);
    printf("Used memory      : %6.2f %s\n", used.value, used.unit);
    printf("Total committed  : %6.2f %s\n", commit_total.value, commit_total.unit);
    printf("Commit limit     : %6.2f %s\n", commit_limit.value, commit_limit.unit);
    printf("Usage            : %6.2f %%\n", stats.usage_percent);
}

int main() {
    cpu_stats_t cpu = get_cpu_stats();
    memory_stats_t ram = get_ram_stats();

    print_cpu_stats(cpu);
    print_ram_stats(ram);

    return 0;
}