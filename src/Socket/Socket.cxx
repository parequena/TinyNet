module;

#include <netinet/ip.h> // socket, AF_INET6, SOCK_DGRAM, IPPROTO_UDP, IPPROTO_IPV6, IPV6_V6ONLY
#include <unistd.h>     // close
#include <cstdint>      // std::size_t
#include <stdexcept>    // std::invalid_argument
#include <cstring>      // strerror
#include <optional>     // std::optional
#include <arpa/inet.h>  // inet_ntop
#include <format>       // std::format

export module TinyNet_Socket;

export namespace TinyNet
{
struct Socket
{
   // Handles a IPv6 UDP Socket
   [[nodiscard]] explicit Socket()
       : fd_{ socket(AF_INET6, SOCK_DGRAM, IPPROTO_UDP) }
   {
      // Enabling IPv4
      int const onlyIPv6{ 0 };
      if (setsockopt(fd_, IPPROTO_IPV6, IPV6_V6ONLY, reinterpret_cast<void const*>(&onlyIPv6), sizeof(onlyIPv6)))
      {
         std::string const error{ std::format(
           "[ ERROR ] : IPv4 could not be enabled on socket -> {}", strerror(errno)) };
         throw std::invalid_argument(error);
      }
   }

   ~Socket() { close(fd_); }

   [[nodiscard]] bool Bind(sockaddr_in6 const& toBind) const noexcept
   {
      return 0 == bind(fd_, reinterpret_cast<sockaddr const*>(&toBind), sizeof(toBind));
   }

   [[nodiscard]] bool SendMessage(sockaddr_in6 const& destination, std::string_view const message) const noexcept
   {
      // Clamp message length to buffer size
      auto const len = std::min(message.size(), BufferSize);

      // Send only the actual message bytes
      auto const sent
        = sendto(fd_, message.data(), len, 0, reinterpret_cast<sockaddr const*>(&destination), sizeof(destination));

      return sent == static_cast<ssize_t>(len);
   }

   [[nodiscard]] std::optional<std::string> RecieveMessage(sockaddr_in6& from) const noexcept
   {
      std::array<std::byte, BufferSize> data{};
      socklen_t size{ sizeof(from) };

      auto const rev = recvfrom(fd_, data.data(), BufferSize, 0, reinterpret_cast<sockaddr*>(&from), &size);
      if (rev == -1)
         return {};

      // Construct string directly from received bytes
      return std::string(reinterpret_cast<const char*>(data.data()), static_cast<std::size_t>(rev));
   }

   [[nodiscard]] static std::optional<std::string> GetIp(sockaddr_in6 const& info) noexcept
   {
      std::array<char, INET6_ADDRSTRLEN> str{};
      auto const ip = inet_ntop(AF_INET6, &info, str.data(), INET6_ADDRSTRLEN);

      if (nullptr == ip)
      {
         return {};
      }

      return ip;
   }

private:
   int fd_{};
   static constexpr std::size_t BufferSize{ 1024UL };
};
} // export namespace TinyNet
