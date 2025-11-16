#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include "multifield.h"
#include "generator.h"
#include "runner.h"
#include <windows.h> 

std::mutex cout_m;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int fields = 3;    
    const int ops = 200000;   
    const std::string prefix = "";

    // --- Генеруємо файли ---
    generateFiles(prefix, ops, fields);
    std::cout << "Files generated: var9.txt, equal.txt, bad.txt\n";

    // --- Завантажуємо команди у пам'ять (щоб IO не рахувати) ---
    auto cmds_a = loadCommands(prefix + "var9.txt");
    auto cmds_b = loadCommands(prefix + "equal.txt");
    auto cmds_c = loadCommands(prefix + "bad.txt");

    // --- 1 потік ---
    {
        std::cout << "\n 1 threads\n";
        MultiField mf(fields);
        long long t_a = runCommands(mf, cmds_a);
        std::cout << "var9:     " << t_a << " us\n";

        MultiField mf2(fields);
        long long t_b = runCommands(mf2, cmds_b);
        std::cout << "equal:    " << t_b << " us\n";

        MultiField mf3(fields);
        long long t_c = runCommands(mf3, cmds_c);
        std::cout << "bad:      " << t_c << " us\n";
    }

    {
        std::cout << "\n 2 threads\n";
        MultiField mf(fields);

        std::thread t1([&]() {
            long long t = runCommands(mf, cmds_a);
            std::lock_guard<std::mutex> lk(cout_m);
            std::cout << "thread1 (var9):     " << t << " us\n";
            });

        std::thread t2([&]() {
            long long t = runCommands(mf, cmds_b);
            std::lock_guard<std::mutex> lk(cout_m);
            std::cout << "thread2 (equal):    " << t << " us\n";
            });

        t1.join();
        t2.join();
    }

    {
         std::cout << "\n 3 threads\n";

         std::thread t1([&]() {
            MultiField mf_local(fields);
            long long t = runCommands(mf_local, cmds_a);
            std::lock_guard<std::mutex> lk(cout_m);
            std::cout << "thread1 (var9):    " << t << " us\n" << std::flush;
            });

         std::thread t2([&]() {
            MultiField mf_local(fields);
            long long t = runCommands(mf_local, cmds_b);
            std::lock_guard<std::mutex> lk(cout_m);
            std::cout << "thread2 (equal):    " << t << " us\n" << std::flush;
            });

         std::thread t3([&]() {
            MultiField mf_local(fields);
            long long t = runCommands(mf_local, cmds_c);
            std::lock_guard<std::mutex> lk(cout_m);
            std::cout << "thread3 (bad):      " << t << " us\n" << std::flush;
            });;

        t1.join();
        t2.join();
        t3.join();
    }

    return 0;
}
