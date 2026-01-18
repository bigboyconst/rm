#include "platform.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <pdh.h>
#include <stdio.h>
#include <psapi.h>

static int get_logical_cpu_count(void) {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return (int)info.dwNumberOfProcessors;
}

static uint64_t get_page_size(void) {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return (uint64_t)info.dwPageSize;
}

cpu_stats_t get_cpu_stats(void) {
    cpu_stats_t stats = {0};
    stats.core_count = get_logical_cpu_count();

    PDH_HQUERY query = NULL;
    PDH_HCOUNTER counters[MAX_CPU_CORES] = {0};

    if (PdhOpenQuery(NULL, 0, &query) != ERROR_SUCCESS) {
        fprintf(stderr, "PdhOpenQuery failed!\n");
    }

    wchar_t path[256];

    for (int i = 0; i < stats.core_count; i++) {
        swprintf(path, 256, L"\\Processor(%d)\\%% Processor Time", i);

        if (PdhAddCounterW(query, path, 0, &counters[i]) != ERROR_SUCCESS) {
            fprintf(stderr, "PdhAddCounter failed for core %d!\n", i);
        }
    }

    // Initialize counters
    PdhCollectQueryData(query);
    Sleep(100);

    // Acquires usable data
    PdhCollectQueryData(query);

    for (int i = 0; i < stats.core_count; i++) {
        PDH_FMT_COUNTERVALUE value;

        if (PdhGetFormattedCounterValue(counters[i], PDH_FMT_DOUBLE, NULL, &value) == ERROR_SUCCESS) {
            stats.usage_percent[i] = value.doubleValue;
            stats.total_usage_percent += value.doubleValue;
        }
        else {
            stats.usage_percent[i] = 0.0;
        }
    }

    stats.total_usage_percent /= stats.core_count;

    PdhCloseQuery(query);
    return stats;
}

memory_stats_t get_ram_stats(void) {
    memory_stats_t stats = {0};

    PERFORMANCE_INFORMATION perf_info;
    // Use GetPerformanceInfo for the commit sizes.
    if (!GetPerformanceInfo(&perf_info, sizeof(perf_info))) {
        fprintf(stderr, "GetPerformanceInfo failed!\n");
    }

    uint64_t page_size = get_page_size();

    stats.commit_total_bytes = perf_info.CommitTotal * page_size;
    stats.commit_limit_bytes = perf_info.CommitLimit * page_size;

    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);

    if (!GlobalMemoryStatusEx(&statex)) {
        fprintf(stderr, "GlobalMemoryStatusEx failed!\n");
    }

    stats.total_bytes = statex.ullTotalPhys;
    stats.available_bytes = statex.ullAvailPhys;
    stats.used_bytes = stats.total_bytes - stats.available_bytes;

    stats.usage_percent = (double)statex.dwMemoryLoad;

    return stats;
}

drive_capacity_stats_t get_drive_stats(void) {
    drive_capacity_stats_t stats = {0};

    return stats;
}

disk_io_stats_t get_disk_io_stats(void) {
    disk_io_stats_t stats = {0};
    
    return stats;
}

gpu_stats_t get_gpu_stats(void) {
    gpu_stats_t stats;

    return stats;
}

network_stats_t get_net_stats(void) {
    network_stats_t stats;

    return stats;
}

system_stats_t get_sys_stats(void) {
    system_stats_t stats;

    return stats;
}