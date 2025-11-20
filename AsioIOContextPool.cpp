#include "AsioIOContextPool.h"

AsioIOContextPool::~AsioIOContextPool()
{
	Stop();
}

boost::asio::io_context& AsioIOContextPool::GetIOContext()
{
	int index = m_nextIOContext.fetch_add(1) % m_IOServices.size();
	return m_IOServices[index];
}

void AsioIOContextPool::Stop()
{
	for (auto& work : m_works) 
	{
		work->get_executor().context().stop();
		work.reset();
	}

	for (auto& t : m_threads) 
	{
		if (t.joinable())
		{
			t.join();
		}
	}
}

AsioIOContextPool::AsioIOContextPool(size_t poolSize):
	m_IOServices(poolSize), m_works(poolSize), 
	m_nextIOContext(0)
{
	for (size_t i = 0; i < poolSize; ++i)
	{
		m_works[i] = std::make_unique<Work>(m_IOServices[i].get_executor());
	}
	for (size_t i = 0; i < m_IOServices.size(); ++i)
	{
		m_threads.emplace_back([this, i]() {
			m_IOServices[i].run();
		});
	}
}
