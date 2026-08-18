/*
 * @Date: 2025-07-10 12:24:45
 * @LastEditors: zhenghaoHeng
 * @LastEditTime: 2025-07-11 15:26:00
 * @FilePath: /GNSS/NMEA_GPS_parse/gngga_parme.h
 * @Describe: 
 */
#ifndef GNGGA_PARME_H
#define GNGGA_PARME_H
#include <stdint.h>
#include "gps.h"
// #include "fmt/format.h"

namespace gps{


    typedef struct
    {
        int Time_h;
        int Time_m;
        double Time_s;

    }UTC;
}

void parse_utc_time(const char* time_str, 
    int* hour, 
    int* minute, 
    double* second) ;
    
double dmmToDd(double dmm) ;



int write_data(const char* filename, uint64_t utc,double lat, 
    double lon);
#endif