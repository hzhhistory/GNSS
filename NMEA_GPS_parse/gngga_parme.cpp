/*
 * @Date: 2025-07-10 12:25:05
 * @LastEditors: zhenghaoHeng
 * @LastEditTime: 2025-07-11 15:26:34
 * @FilePath: /GNSS/NMEA_GPS_parse/gngga_parme.cpp
 * @Describe: 
 */
#include "gngga_parme.h"
#include<unistd.h>
#include <stdio.h>
#include<stdint.h>
#include<cerrno>
gps::UTC utc_data;

void parse_utc_time(const char* time_str, 
    int* hour, 
    int* minute, 
    double* second) 
{
// 检查输入有效性
if (strlen(time_str) < 6) {
fprintf(stderr, "错误: 时间字符串太短\n");
return;
}

// 临时缓冲区存储各部分
char hour_str[3] = {0};
char min_str[3] = {0};
char sec_str[7] = {0}; // 包括整数秒和小数秒

// 提取小时部分 (前2字符)
strncpy(hour_str, time_str, 2);
*hour = atoi(hour_str);

// 提取分钟部分 (位置2-3)
strncpy(min_str, time_str + 2, 2);
*minute = atoi(min_str);

// 提取秒部分 (位置4开始)
strcpy(sec_str, time_str + 4);
*second = atof(sec_str);

// 验证数值范围
if (*hour < 0 || *hour > 23) {
fprintf(stderr, "警告: 小时值超出范围 (0-23)\n");
}
if (*minute < 0 || *minute > 59) {
fprintf(stderr, "警告: 分钟值超出范围 (0-59)\n");
}
if (*second < 0.0 || *second >= 60.0) {
fprintf(stderr, "警告: 秒值超出范围 (0-59.999)\n");
}
}


// 度分格式转度格式
double dmmToDd(double dmm) {
    int degrees = static_cast<int>(dmm / 100); 
    double minutes = dmm - degrees * 100;     
    return degrees + minutes / 60;     
}

int write_data(const char* filename,uint64_t utc,double lat, 
    double lon)
{


// 打印当前工作目录
char cwd[1024];
char buffer[10];
if (getcwd(cwd, sizeof(cwd)) != NULL) {
printf("[调试] 当前工作目录: %s\n", cwd);
} else {
perror("获取工作目录失败");
}

FILE* file = fopen(filename, "a");
if (file == NULL) {
// 输出具体错误原因和路径
fprintf(stderr, "[致命错误] 无法创建文件 '%s'\n", filename);
perror("  具体系统错误");
fprintf(stderr, "  错误码: %d\n", errno);
return -1;
}



int bytes = fprintf(file, "%ld,%lf,%lf\n", utc,lat,lon);
if (bytes < 0) {
perror("写入文件内容失败");
fclose(file);
return -1;
}

if (fclose(file) != 0) {  // 确保关闭成功
perror("关闭文件失败");
return -1;
}

printf("[调试] 成功写入 %d 字节到 %s\n", bytes, filename);
return 0;
}

