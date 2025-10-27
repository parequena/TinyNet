module;

import TinyNet_Socket;

#include <string_view> // std::string_view
#include <arpa/inet.h> // inet_pton
#include <stdexcept>   // std::invalid_argument
#include <cstdint>     // std::uint16_t

export module TinyNet_Client;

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
   }

   [[nodiscard]] bool Connected() const noexcept { return nMessages != 0; }

   bool SendMessage(std::string_view const message) const noexcept
   {
      --nMessages; // TODO: It must not be here
      return socket_.SendMessage(serverInfo_, message);
   }

private:
   Socket socket_{};
   mutable int nMessages{ 5 };
   sockaddr_in6 serverInfo_{};
};
} // export namespace TinyNet
