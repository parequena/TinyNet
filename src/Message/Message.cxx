module;

#include <print>       //std::println
#include <cstdint>     // std::uint8_t
#include <string>      // std::string
#include <string_view> // std::string_view
#include <cstring>     // std::memcpy

export module TinyNet_Message;

namespace TinyNet::helpers
{
template <std::size_t N> struct size
{
   // clang-format off
   using type =
      std::conditional_t<(N <= std::numeric_limits<std::uint8_t>::max()), // Lesser than uint8 max
         std::uint8_t,
         std::conditional_t<(N <= std::numeric_limits<std::uint16_t>::max()),  // Lesser than uint16 max
            std::uint16_t,
            std::uint32_t>>;
   // clang-format on
};
};

export namespace TinyNet
{
template <std::size_t capacity> struct Message
{
   using size_type = helpers::size<capacity>::type;
   using Buffer_t = std::array<std::uint8_t, capacity>;

   enum struct Type_t : std::uint8_t
   {
      RAW_STRING,
      CLIENT_CONNECT,
      SERVER_CONNECTION_OK,
      SERVER_CONNECTION_NOK,
      MESSAGE_ERROR
   };

   constexpr static void say() { std::println("Message"); }

   [[nodiscard]] Message(Type_t const type, std::string_view const data)
       : type_{ type }
       , size_{ size_type(data.size()) }
       , data_{ data.data() }
   {
   }

   [[nodiscard]] Message(std::string_view const data)
       : Message{ Type_t::RAW_STRING, data }
   {
   }

   [[nodiscard]] explicit Message(Type_t const type)
       : Message{ type, "" }
   {
   }

   [[nodiscard]] explicit Message(Buffer_t const& buffer)
   {
      type_ = static_cast<Type_t>(buffer[0]);
      std::memcpy(&size_, buffer.data() + sizeof(type_), sizeof(size_));
      data_.assign(reinterpret_cast<const char*>(buffer.data() + sizeof(type_) + sizeof(size_)), size_);
   }

   Buffer_t GetBuffer() const
   {
      Buffer_t ret{};
      ret[0] = std::uint8_t(type_ );
      std::memcpy(ret.data() + sizeof(type_), &size_, sizeof(size_));
      std::memcpy(ret.data() + sizeof(type_) + sizeof(size_), data_.data(), size_);

      return ret;
   }

   [[nodiscard]] constexpr Type_t Type() const { return type_; }
   [[nodiscard]] static constexpr Type_t Error() { return Type_t::MESSAGE_ERROR; }
   [[nodiscard]] static constexpr std::size_t Capacity() { return capacity; }
   [[nodiscard]] constexpr size_type Size() const { return size_; }
   [[nodiscard]] static constexpr std::size_t DataCapacity() { return Capacity() - sizeof(Type_t) - sizeof(size_type); }
   [[nodiscard]] std::string Data() const { return data_; }

private:
   Type_t type_{ Type_t::MESSAGE_ERROR };
   size_type size_{};
   std::string data_{};
};
} // export namespace TinyNet
