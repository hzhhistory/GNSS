cmake_minimum_required(VERSION  3.1)

project(PARE_GNSS)
add_subdirectory(NMEA_GPS_parse)
add_subdirectory(serial)
add_subdirectory(fmt)
add_executable(PARE_GNSS parme_gnss.cpp)

# add_executable(PARE_GNSS test_gps_parser.cpp)

target_include_directories(PARE_GNSS PRIVATE serial/include)



target_link_libraries(PARE_GNSS PRIVATE 
                                GNSS
                                serial
                                fmt)