add_executable(server net/server.c)
target_link_libraries(server PRIVATE crossc)

add_executable(client net/client.c)
target_link_libraries(client PRIVATE crossc)
