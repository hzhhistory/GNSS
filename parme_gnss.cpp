/*
 * @Date: 2025-07-07 10:10:18
 * @LastEditors: zhenghaoHeng
 * @LastEditTime: 2025-07-11 15:37:18
 * @FilePath: /GNSS/parme_gnss.cpp
 * @Describe: 
 */
#include<iostream>
#include<unistd.h>
#include "serial/serial.h"
#include "fmt/printf.h"
#include <stdio.h>
#include "gps.h"
#include "gngga_parme.h"
#include <vector>
#include <string>
#include<time.h>

extern gps::UTC utc_data;

class UART
{
private:
    serial::Serial *ser;

public:
    virtual bool open()
    {
        ser->open();
        return true;
    }
    virtual bool close()
    {
        ser->close();
        return true;
    }
    virtual bool isOpen()
    {
        return ser->isOpen();
    }
    virtual bool isBusy()
    {
        return false;
    }

    virtual uint32_t inPutBytes(std::string &buffer)
    {
        // Read until newline or max 1024 bytes
        size_t bytes_read = ser->readline(buffer, 1024, "\r\n");
        if (bytes_read > 0) {
            return bytes_read;
        }
        return 0;
    }

    virtual uint32_t outPutBytes(const std::string &byte)
    {
        return ser->write(byte);
    }

    UART(const std::string &port)
    {
        ser = new serial::Serial(port, 230400, serial::Timeout::simpleTimeout(500));
    }
    ~UART()
    {
        ser->close();
    }
};





int main(int argc, char* argv[])
{
    GPS gps;
    tm timeinfo{};
    int day, month, year;
    unsigned char i;
    UART *serial = new UART("/dev/ttyUSB0");
    char gps_data[1024];
    if (serial->isOpen()) {
    
        fmt::print("串口打开成功!\n");
    } else {
      
        fmt::println("错误：无法打开串口！");
        return EXIT_FAILURE;
    }
    serial->outPutBytes("UNLOG\r\n");
    serial->outPutBytes("GNRMC 0.1\r\n");
    
    // 初始化GPS数据缓冲区
    memset(gps_data, 0, sizeof(gps_data));
    
    for(;;)
    {
        std::string buffer;
        // 正确读取串口数据
        if(serial->inPutBytes(buffer) > 0)
        {
            // 检查数据有效性
            if(buffer.empty() || buffer.find("$GNRMC") == std::string::npos) {
                fmt::println("警告: 收到无效数据: {}", buffer);
                continue;
            }

            fmt::print("收到数据：{}\n", buffer);
            
            try {
                // 确保以null结尾
                strncpy(gps_data, buffer.c_str(), sizeof(gps_data)-1);
                gps_data[sizeof(gps_data)-1] = '\0';
                
                gps = gps_data_parse(gps_data, buffer.size());
                
                // // 检查解析结果有效性
                // if(gps.rmc_data. == 0) {
                //     fmt::println("警告: 无效的GPS定位数据");
                //     continue;
                // }
                parse_utc_time(gps.rmc_data.utc, &utc_data.Time_h, &utc_data.Time_m, &utc_data.Time_s);
                gps.rmc_data.lat = dmmToDd( gps.rmc_data.lat);
                gps.rmc_data.lon = dmmToDd(gps.rmc_data.lon);
               
                sscanf( gps.rmc_data.date, "%2d%2d%2d", &day, &month, &year); 
                year += 2000;
                fmt::println("RMC:lat{}",gps.rmc_data.lat);
                fmt::println("RMC:lon{}",gps.rmc_data.lon);
                timeinfo.tm_year=year-1900; 
                timeinfo.tm_mon=month-1; 
                timeinfo.tm_mday=day; 
                timeinfo.tm_hour=utc_data.Time_h+8;
                timeinfo.tm_min=utc_data.Time_m;
                timeinfo.tm_sec=utc_data.Time_s;
                time_t epoch=mktime(&timeinfo);
                uint64_t epoch_ms = static_cast<uint64_t>(epoch) ;
                // 写入日志文件
                if(write_data("/home/ubuntu/GNSS/Gnss.log",epoch_ms, gps.rmc_data.lat, gps.rmc_data.lon) != 0) {
                    fmt::println("错误: 写入日志文件失败");
                }

                // 显示位置信息
                if(gps.rmc_data.lat_dir == 'N') {
                    fmt::println("*************************");
                    fmt::println("北纬度:{:.4f}", gps.rmc_data.lat);
                }

                if(gps.rmc_data.lon_dir == 'E') {
                    fmt::println("*************************");
                    fmt::println("东经度:{:.4f}", gps.rmc_data.lon);
                }
                
            //     fmt::println("*************************");
            //     // fmt::println("海拔高度:{} 米", gps.rmc_data.alt);
            } 
            catch(const std::exception& e) {
                fmt::println("错误: 数据处理异常 - {}", e.what());
            }
            
            sleep(1);
        }
        else {
            fmt::println("警告: 未收到有效数据");
            sleep(1);
        }
    }

    return 0;
}
