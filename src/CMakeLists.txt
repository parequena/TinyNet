add_subdirectory(Message)
add_subdirectory(Socket)
add_subdirectory(Server)
add_subdirectory(Client)

add_library(TinyNet INTERFACE)
set_property(TARGET TinyNet PROPERTY COMPILE_WARNING_AS_ERROR ON)
target_link_libraries(TinyNet INTERFACE Message Socket Server Client ${CXX_SANITIZERS_FLAGS})
