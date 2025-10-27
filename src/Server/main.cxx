import TinyNet_Server;

#include <iostream> // std::cin
#include <print>    // std::println
#include <span>     // std::span
#include <vector>   // std::vector
#include <ranges>   // std::ranges::subrange

static int better_main(std::span<std::string> const args)
{
   if (args.size() < 1)
   {
      std::cerr << "Failed with arguments, try executing:\n./executable <port_number>\n";
      return EXIT_FAILURE;
   }

   int const original_port{ std::stoi(args[0]) };
   int const uint16_max = 0xffff; // std::numeric_limits<std::uint16_t>::max();
   if (original_port < 0 || original_port > uint16_max)
   {
      std::println("ERROR: Port number invalid, found: {}, must be in range: [ 0 - {} ]", original_port, uint16_max);
      return EXIT_FAILURE;
   }

   auto const port = static_cast<std::uint16_t>(original_port);
   TinyNet::Server<1> server{ port };
   while (true)
   {
      server.RecieveMessage();
   }

   return EXIT_SUCCESS;
}

int main(int const argc, char const* const* const argv)
{
   auto result = std::ranges::subrange(&argv[1], &argv[argc]);
   std::vector<std::string> args{ result.begin(), result.end() };

   return better_main(args);
}
