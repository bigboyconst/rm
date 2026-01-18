#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

// CPU

#define MAX_CPU_CORES 64

typedef struct {
    int core_count;
    double total_usage_percent;
    double usage_percent[MAX_CPU_CORES];
} cpu_stats_t;

cpu_stats_t get_cpu_stats(void);

// RAM

typedef struct {
    uint64_t total_bytes;
    uint64_t available_bytes;
    uint64_t used_bytes;

    uint64_t commit_total_bytes;
    uint64_t commit_limit_bytes;

    double usage_percent;
} memory_stats_t;

memory_stats_t get_ram_stats(void);

// DRIVE CAPACITY

#define MAX_DRIVES 26

typedef struct {
    char name[8]; // e.g. "C:\"
    uint64_t total_bytes;
    uint64_t free_bytes;
    uint64_t used_bytes;
    double usage_percent;
} drive_capacity_t;

typedef struct {
    int drive_count;
    drive_capacity_t drives[MAX_DRIVES];
} drive_capacity_stats_t;

drive_capacity_stats_t get_drive_stats(void);

// DISK I/O

#define MAX_PHYSICAL_DISKS 16

typedef struct {
    char name[32];
    double read_bytes_per_sec;
    double write_bytes_per_sec;
    double busy_percent;
} disk_io_t;

typedef struct {
    int disk_count;
    disk_io_t disks[MAX_PHYSICAL_DISKS];
} disk_io_stats_t;

disk_io_stats_t get_disk_io_stats(void);

// GPU

typedef struct {
    uint64_t dedicated_total_bytes;
    uint64_t dedicated_used_bytes;

    uint64_t shared_total_bytes;
    uint64_t shared_used_bytes;
} gpu_memory_t;

#define MAX_GPU_ENGINES 32

typedef struct {
    char engine_name[64];
    double usage_percent;
} gpu_engine_t;

typedef struct {
    int engine_count;
    gpu_engine_t engines[MAX_GPU_ENGINES];

    double total_usage_percent;
} gpu_usage_stats_t;

typedef struct {
    char name[128];
    gpu_usage_stats_t usage;
    gpu_memory_t memory;
} gpu_stats_t;

gpu_stats_t get_gpu_stats(void);

// NETWORK

#define MAX_NET_ADAPTERS 16

typedef struct {
    char name[64];
    uint64_t bytes_sent;
    uint64_t bytes_received;

    double send_bytes_per_sec;
    double recv_bytes_per_sec;
} net_adapter_t;

typedef struct {
    int adapter_count;
    net_adapter_t adapters[MAX_NET_ADAPTERS];
} network_stats_t;

network_stats_t get_net_stats(void);

// SYSTEM

typedef struct {
    cpu_stats_t             cpu;
    memory_stats_t          ram;
    drive_capacity_stats_t  drives;
    disk_io_stats_t         disk_io;
    gpu_stats_t             gpu;
    network_stats_t         net;
} system_stats_t;

system_stats_t get_sys_stats(void);

#endif // PLATFORM_H