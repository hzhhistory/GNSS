#include "gps.h"
#include<iostream>
#include"fmt/base.h"
#include "gngga_parme.h"

int main()
{
    int year, month, day;
  char data[]="110725";
  double lat = dmmToDd(3047.07537083);
  fmt::print("Latitude: {}\n", lat);
  sscanf(data, "%2d%2d%2d", &day, &month, &year); 

  fmt::print("Latitude: {2},{1},{0}\n", day,month,year+2000);
    return 0;

}

