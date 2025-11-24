module;

#include <print>        // std::println
#include <memory>       // std::unique_ptr
#include <netinet/ip.h> // sockaddr_in6, AF_INET6
#include <stdexcept>    // std::invalid_argument
#include <cstdint>      // std::uint16_t
#include <optional>     // std::optional
#include <string>       // std::string

export module TinyNet_Server;

import TinyNet_Socket;

export namespace TinyNet
{
template <std::size_t capacity> struct Server
{
   [[nodiscard]] explicit Server(std::uint16_t const port)
       : port_{ port }
   {
      sockaddr_in6 serverInfo{};
      serverInfo.sin6_family = AF_INET6;
      serverInfo.sin6_addr = in6addr_any;
      serverInfo.sin6_port = htons(port_);

      socket_ = std::make_unique<Socket>(1000);
      if (!socket_->Bind(serverInfo))
      {
         throw std::invalid_argument("[ ERROR ] : Server could not bind address to socket");
      }
   }

   [[nodiscard]] std::optional<std::string> RecieveMessage(sockaddr_in6& clientInfo) noexcept
   {
      auto const& message = socket_->RecieveMessage(clientInfo);
      if (message.Type() == Message256::Error())
      {
         return std::nullopt;
      }

      if (message.Type() == Message256::Type_t::CLIENT_CONNECT)
      {
         return HandleConnection(clientInfo) ? "Client connected" : "Client not connected";
      }

      return message.Data();
   }

   [[nodiscard]] bool SendMessage(sockaddr_in6 const& destination, Message256 const& message) const noexcept
   {
      return socket_->SendMessage(destination, message);
   }

private:
   std::size_t nClients_{ 0 };
   std::unique_ptr<Socket> socket_{};
   std::uint16_t port_{};

   bool HandleConnection(sockaddr_in6 const& clientInfo) noexcept
   {
      if (nClients_ >= capacity)
      {
         // It always must return false
         return false && SendMessage(clientInfo, Message256{ Message256::Type_t::SERVER_CONNECTION_NOK });
      }

      ++nClients_;
      return SendMessage(clientInfo, Message256{ Message256::Type_t::SERVER_CONNECTION_OK });
   }
};
} // export namespace TinyNet
