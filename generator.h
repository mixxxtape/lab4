#pragma once
#include <string>
#include <fstream>
#include <random>
#include <vector>
#include <cassert>

inline void generateFiles(const std::string& prefix, int ops, int fields = 3) {
    assert(fields == 3);

    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<> uni(0.0, 1.0);
    std::uniform_int_distribution<> fieldDist(0, fields - 1);

    {
        std::ofstream f(prefix + "var9.txt");
        const double read_total = 0.60;
        const double write_total = 0.25;
        const double string_total = 0.15;

        const double read0 = 0.10;
        const double read1 = 0.10;
        const double read2 = 0.40;

        const double write0 = 0.10;
        const double write1 = 0.10;
        const double write2 = 0.05;

        for (int i = 0; i < ops; ++i) {
            double r = uni(rng);
            if (r < read_total) {
                double rr = r / read_total;
                if (rr < read0 / (read0 + read1 + read2))
                    f << "read 0\n";
                else if (rr < (read0 + read1) / (read0 + read1 + read2))
                    f << "read 1\n";
                else
                    f << "read 2\n";
            }
            else if (r < read_total + write_total) {
                double rr = (r - read_total) / write_total;
                if (rr < write0 / (write0 + write1 + write2))
                    f << "write 0 1\n";
                else if (rr < (write0 + write1) / (write0 + write1 + write2))
                    f << "write 1 1\n";
                else
                    f << "write 2 1\n";
            }
            else {
                f << "string\n";
            }
        }
    }

    {
        std::ofstream f(prefix + "equal.txt");
        for (int i = 0; i < ops; ++i) {
            double r = uni(rng);
            if (r < 1.0 / 3.0) {
                int fld = fieldDist(rng);
                f << "read " << fld << "\n";
            }
            else if (r < 2.0 / 3.0) {
                int fld = fieldDist(rng);
                f << "write " << fld << " 1\n";
            }
            else {
                f << "string\n";
            }
        }
    }
 
    {
        std::ofstream f(prefix + "bad.txt");
        const double read_total = 0.05;
        const double write_total = 0.90;
        const double string_total = 0.05;

        for (int i = 0; i < ops; ++i) {
            double r = uni(rng);
            if (r < read_total) {
                f << "read 0\n"; 
            }
            else if (r < read_total + write_total) {
                double rr = (r - read_total) / write_total;
                if (rr < 0.80) f << "write 0 1\n";
                else if (rr < 0.90) f << "write 1 1\n";
                else f << "write 2 1\n"; 
            }
            else {
                f << "string\n";
            }
        }
    }
}
