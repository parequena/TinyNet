import TinyNet_Client;

#include <cstdlib>  // EXIT_FAILURE, EXIT_SUCCESS
#include <cstdint>  // std::uint16_t
#include <iostream> // std::cin
#include <print>    // std::println
#include <span>     // std::span
#include <vector>   // std::vector
#include <ranges>   // std::ranges::subrange
#include <string>   // std::stoi, std::string

namespace
{
int better_main(std::span<std::string> const args)
{
   if (args.size() < 2)
   {
      std::println("Failed with arguments, try executing:\n./executable <server_address> <server_port>");
      return EXIT_FAILURE;
   }

   int const original_port{ std::stoi(args[1]) };
   static constexpr int const uint16_max = 0xffff; // std::numeric_limits<std::uint16_t>::max();
   if (original_port < 0 || original_port > uint16_max)
   {
      std::println("ERROR: Port number invalid, found: {}, must be in range: [ 0 - {} ]", original_port, uint16_max);
      return EXIT_FAILURE;
   }

   auto const port = static_cast<std::uint16_t>(original_port);
   TinyNet::Client const client{ args[0], port };

   std::string buffer{};
   if (!client.Connected())
   {
      std::println("Client was not connected!");
   }
   while (client.Connected())
   {
      std::println("Message to server:");
      std::getline(std::cin, buffer);
      if (!client.SendMessage(buffer))
      {
         std::println("[ ERROR ] Could not send message: {}", buffer);
      }
   }

   return EXIT_SUCCESS;
}
}

int main(int const argc, char const* const* const argv)
{
   auto result = std::ranges::subrange(&argv[1], &argv[argc]);
   std::vector<std::string> args{ result.begin(), result.end() };
   args.emplace_back("127.0.0.0");
   args.emplace_back("1234");

   return better_main(args);
}
