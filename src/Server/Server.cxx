module;

import TinyNet_Socket;

#include <print>        // std::println
#include <memory>       // std::unique_ptr
#include <netinet/ip.h> // sockaddr_in6, AF_INET6
#include <stdexcept>    // std::invalid_argument
#include <cstdint>      // std::uint16_t

export module TinyNet_Server;

export namespace TinyNet
{
template <std::size_t N> struct Server
{
   [[nodiscard]] explicit Server(std::uint16_t const port)
       : port_{ port }
   {
      sockaddr_in6 serverInfo{};
      serverInfo.sin6_family = AF_INET6;
      serverInfo.sin6_addr = in6addr_any;
      serverInfo.sin6_port = htons(port_);

      socket_ = std::make_unique<Socket>();
      if (!socket_->Bind(serverInfo))
      {
         throw std::invalid_argument("[ ERROR ] : Server could not bind address to socket");
      }
   }

   void RecieveMessage() const noexcept
   {
      auto GetOptValue = [](std::optional<std::string> const& opt) { return opt.has_value() ? opt.value() : ""; };

      sockaddr_in6 clientInfo{};
      auto const& recieved = GetOptValue(socket_->RecieveMessage(clientInfo));
      auto const& ip = GetOptValue(Socket::GetIp(clientInfo));

      std::println("[ {} ] : {}", ip, recieved);
   }

private:
   static constexpr std::size_t MaxClients{ N };
   std::unique_ptr<Socket> socket_{};
   std::uint16_t port_{};
};
} // export namespace TinyNet
