add_cpp_module(Server
   FILES
      Server.cxx
   LIBS
      Socket
)

# Testing main
add_executable(server_main main.cxx)
target_compile_options(server_main PRIVATE ${CXX_ALL_FLAGS})
set_property(TARGET server_main PROPERTY COMPILE_WARNING_AS_ERROR ON)
target_compile_features(server_main PRIVATE cxx_std_26)
target_link_libraries(server_main PRIVATE Server ${CXX_SANITIZERS_FLAGS})
