#pragma once
#include "Singleton.h"
#include <vector>
#include <thread>
#include <boost/asio.hpp>

class AsioIOContextPool : public Singleton<AsioIOContextPool>
{
public:
    friend Singleton<AsioIOContextPool>;
public:
    using IOContext = boost::asio::io_context;
    using Work = boost::asio::executor_work_guard<boost::asio::io_context::executor_type>;
    using UniqueWork = std::unique_ptr<Work>;
public:
    ~AsioIOContextPool();
    AsioIOContextPool(const AsioIOContextPool& other) = delete;
    AsioIOContextPool& operator=(const AsioIOContextPool& other) = delete;
public:
    boost::asio::io_context& GetIOContext();
    void Stop();
private:
    AsioIOContextPool(size_t poolSize = std::thread::hardware_concurrency());
private:
    //每一个线程都对应一个 io_context,每一个 io_context 都对应一个Work
    //这三者的数量是相同的
    std::vector<IOContext> m_IOServices;
    std::vector<UniqueWork> m_works;
    std::vector<std::thread> m_threads;
    std::atomic_int m_nextIOContext;

    std::mutex m_mutex;
};

