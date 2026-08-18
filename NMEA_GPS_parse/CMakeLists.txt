add_library(GNSS)

file(GLOB LIBSRC 
    ${CMAKE_CURRENT_SOURCE_DIR}/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

target_sources(GNSS PRIVATE 
                ${LIBSRC})

target_include_directories(GNSS
                            PUBLIC
                            ${CMAKE_CURRENT_SOURCE_DIR})   

# target_link_libraries(yt_opt PRIVATE
# yt_pack)