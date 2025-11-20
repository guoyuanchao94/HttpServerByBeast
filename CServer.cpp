#include "CServer.h"
#include "HttpConnection.h"
#include "AsioIOContextPool.h"

CServer::CServer(boost::asio::io_context& context, short int port):
	m_conetxt(context),
	m_acceptor(context, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port))
{

}

// 开启监听服务
void CServer::Start()
{
	// 来一个请求，我们创建一个 HttpConnection 对象取和这个对端进行通信
	// 来一个请求我们从 io_context 池中取出一个对象去处理任务
	auto& context = AsioIOContextPool::GetInstance()->GetIOContext();
	std::shared_ptr<HttpConnection> connection = std::make_shared<HttpConnection>(context);
	auto self = shared_from_this();
	m_acceptor.async_accept(connection->GetSocket(), [self, connection](boost::system::error_code error)
	{
		// 通过 connection 去处理连接请求
		connection->Start();
		// 监听下一次的连接
		self->Start();
	});
}
