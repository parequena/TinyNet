module;

#include <sys/socket.h> // AF_INET6, AF_INET
#include <arpa/inet.h>  // inet_pton
#include <netinet/in.h> // htons
#include <string_view>  // std::string_view
#include <stdexcept>    // std::invalid_argument
#include <optional>     // std::optional
#include <cstdint>      // std::uint16_t
#include <string>       // std::string

export module TinyNet_Client;

import TinyNet_Socket;

export namespace TinyNet
{
struct Client
{
   [[nodiscard]] explicit Client(std::string const& serverIp, std::uint16_t const serverPort)
   {
      serverInfo_.sin6_family = AF_INET6;
      serverInfo_.sin6_port = htons(serverPort);

      // Try IPv6 connection
      if (1 != inet_pton(AF_INET6, serverIp.data(), &serverInfo_.sin6_addr))
      {
         auto const mappedIPv4{ "::ffff:" + serverIp };
         if (1 != inet_pton(AF_INET6, mappedIPv4.data(), &serverInfo_.sin6_addr))
         {
            throw std::invalid_argument("[ ERROR ] : Client could not connect to Server (checked IPv6 and IPv4)");
         }
      }

      connected_ = Connect();
   }

   [[nodiscard]] bool Connected() const noexcept { return connected_; }

   [[nodiscard]] bool SendMessage(std::string_view const message) const noexcept
   {
      if (!Connected())
      {
         return false;
      }
      return socket_.SendMessage(serverInfo_, message);
   }

   [[nodiscard]] std::optional<std::string> RecieveMessage() const noexcept
   {
      if (!Connected())
      {
         return std::nullopt;
      }
      sockaddr_in6 senderInfo{};
      auto const& message = socket_.RecieveMessage(senderInfo);
      if (message.Type() == Message256::Error())
      {
         return std::nullopt;
      }
      return message.Data();
   }

private:
   Socket socket_{ 50 };
   sockaddr_in6 serverInfo_{};
   bool connected_{ false };

   bool Connect() noexcept
   {
      bool sent = socket_.SendMessage(serverInfo_, Message256{ Message256::Type_t::CLIENT_CONNECT });
      if (!sent)
      {
         return false;
      }
      auto const& message = socket_.RecieveMessage(serverInfo_);
      return message.Type() == Message256::Type_t::SERVER_CONNECTION_OK;
   }
};
} // export namespace TinyNet
