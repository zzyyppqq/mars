//
// Created by aecg on 2025/11/24.
//


#include <string>
#include <iostream>
#include <vector>
#include <unistd.h>
#include <sys/syscall.h>

#include "mars/comm/xlogger/xlogger.h"
#include "mars/xlog/appender.h"
#include "mars/xlog/xlogger_interface.h"
#include "comm/autobuffer.h"

uintptr_t Xlog_newXlogInstance(const mars::xlog::XLogConfig &config, TLogLevel level) {

    mars::comm::XloggerCategory *category = mars::xlog::NewXloggerInstance(config, (TLogLevel) level);
    if (nullptr == category) {
        return 0;
    }
    return reinterpret_cast<uintptr_t>(category);
    // return category;
}

void Xlog_logWrite2(uintptr_t log_instance_ptr, char *tag, char *filename, char *log_cstr) {
    // 直接系统调用获取线程ID
    pid_t thread_id = syscall(SYS_gettid);

    XLoggerInfo xlog_info = XLOGGER_INFO_INITIALIZER;
    gettimeofday(&xlog_info.timeval, NULL);
    xlog_info.level = TLogLevel::kLevelDebug;
    xlog_info.line = 0;
    xlog_info.pid = getpid();
    xlog_info.tid = thread_id;
    xlog_info.maintid = thread_id;
    xlog_info.tag = tag;
    xlog_info.filename = filename;
    xlog_info.func_name = "";

    mars::xlog::XloggerWrite(log_instance_ptr, &xlog_info, NULL == log_cstr ? "NULL == log" : log_cstr);

}

void append(const mars::xlog::XLogConfig &config, TLogLevel level) {
    appender_open(config);
    xlogger_SetLevel(TLogLevel::kLevelDebug);

    Xlog_logWrite2(0, "debug_log", "debug", "I am DebugLog");
}


void auto_buffer_test0() {
    const char *str = "Hello";
    // str 是 const char* 类型
    // 编译器选择: operator<<(const char*)
    std::cout << "str: " << str << std::endl;
    void *str_ptr = (void *) str;
    // str_ptr 是 void* 类型
    // 编译器选择: operator<<(const void*)
    std::cout << "str_ptr: " << str_ptr << std::endl; // 打印指针地址
    // 验证类型
    std::cout << "str 类型: " << typeid(str).name() << std::endl;
    std::cout << "str_ptr 类型: " << typeid(str_ptr).name() << std::endl;
    // 关键：将 void* 转换回 char*
    char *c_ptr = static_cast<char *>(str_ptr);
    std::cout << "c_ptr内容: " << c_ptr << std::endl;

    // 创建一个缓冲区
    AutoBuffer buf;
    const char *str1 = "Hello World!";
    buf.Write(str1);

    void *data_ptr = buf.Ptr();
    size_t data_size = buf.Length();
    std::cout << "buf data_size: " << data_size << std::endl;

    std::cout << "buf data_ptr: " << data_ptr << std::endl;
    char *char_ptr = static_cast<char *>(data_ptr);
    std::cout << "buf char_ptr: " << char_ptr << std::endl;
}

void auto_buffer_test() {
    // 创建一个缓冲区
    AutoBuffer buf;
    int data = 42;
    const char *str = "Hello, AutoBuffer";
    int len = strlen(str);
    std::cout << "str len: " << len << std::endl;

    // 写入数据
    buf.Write(data);      // 写入一个整数
    buf.Write(str);       // 写入字符串（不含结尾'\0'）

    std::cout << "buf pos: " << buf.Pos() << std::endl;
    std::cout << "buf Length: " << buf.Length() << std::endl;
    std::cout << "buf Capacity: " << buf.Capacity() << std::endl;


    // 重置读取位置到开头
    buf.Seek(0, AutoBuffer::ESeekStart);

    std::cout << "after buf pos: " << buf.Pos() << std::endl;
    std::cout << "after buf Length: " << buf.Length() << std::endl;
    std::cout << "after buf Capacity: " << buf.Capacity() << std::endl;

    // 读取数据
    int read_data;
    buf.Read(read_data);  // 读取整数
    std::cout << "read data: " << read_data << std::endl;
    std::cout << "read pos: " << buf.Pos() << std::endl;

    char read_str[50];
    size_t str_len = strlen(str);
    size_t read_len = buf.Read(read_str, str_len); // 读取字符串
    std::cout << "read read_len: " << read_len << std::endl;
    read_str[read_len] = '\0'; // 手动添加字符串结束符
    std::cout << "read read_str: " << read_str << std::endl;
}

void xlog_test() {
    std::string logdir_str = "/Users/aecg/CLionProjects/mars/mars/test";
    std::string nameprefix_str = "debug";
    std::string pubkey_str = "";
    int compresslevel = 0;
    std::string cachedir_str = "";
    int cachedays = 0;
    mars::xlog::XLogConfig config = {mars::xlog::TAppenderMode::kAppenderAsync,
                                     logdir_str,
                                     nameprefix_str,
                                     pubkey_str,
                                     mars::xlog::TCompressMode::kZstd,
                                     compresslevel,
                                     cachedir_str,
                                     cachedays};

    uintptr_t log_instance_ptr = Xlog_newXlogInstance(config, TLogLevel::kLevelDebug);
    Xlog_logWrite2(log_instance_ptr, "debug_log", "debug", "I am DebugLog");


}

int main() {
    xlog_test();
    auto_buffer_test0();
    auto_buffer_test();
}