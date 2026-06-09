// Optional: use this only if your FPS fix has a worker loop that reapplies
// sched_setaffinity every 1000 ms. Apply affinity once per new thread instead.

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <sys/syscall.h>
#include <unistd.h>

static uint64_t BuildAffinityMask()
{
    long cpuCount = sysconf(_SC_NPROCESSORS_CONF);
    if (cpuCount <= 0)
        cpuCount = 8;

    cpuCount = std::min<long>(cpuCount, 64);

    uint64_t mask = 0;
    for (long cpu = 0; cpu < cpuCount; ++cpu)
        mask |= (1ULL << cpu);

    return mask ? mask : 0xff;
}

static bool SetThreadAffinityMask(pid_t tid, uint64_t mask)
{
    return syscall(__NR_sched_setaffinity, tid, sizeof(mask), &mask) == 0;
}

void CFPSFix::PushThread(pid_t tid)
{
    if (tid <= 0)
        return;

    std::lock_guard<std::mutex> lock(m_Mutex);

    if (std::find(m_Threads.begin(), m_Threads.end(), tid) == m_Threads.end()) {
        m_Threads.push_back(tid);
        const uint64_t mask = BuildAffinityMask();
        if (!SetThreadAffinityMask(tid, mask))
            FLog("[FPS] sched_setaffinity failed tid=%d errno=%d", tid, errno);
    }
}

