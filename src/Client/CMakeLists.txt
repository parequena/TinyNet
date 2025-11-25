add_cpp_module(Client
   FILES
      Client.cxx
   LIBS
      Socket
)

# Testing main
add_executable(client_main main.cxx)
target_compile_options(client_main PRIVATE ${CXX_ALL_FLAGS})
set_property(TARGET client_main PROPERTY COMPILE_WARNING_AS_ERROR ON)
target_compile_features(client_main PRIVATE cxx_std_26)
target_link_libraries(client_main PRIVATE Client ${CXX_SANITIZERS_FLAGS})
