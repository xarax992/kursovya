#pragma once
#include <algorithm>
#include <cmath>
#include <set>
#include <string>
#include <vector>
#include "../../json.hpp"

namespace TaskVariant {

    struct Input {
        long long number = 0;
        std::string method = "trial_division";
        std::vector<long long> seq;
    };

    struct Output {
        bool is_prime = false;
        long long iterations = 0;
        std::string divisors;
        int prime_count = 0;
        double avg = 0.0;
    };

    inline std::string validate(const Input& in) {
        if (in.number < 2 || in.number > 1000000000LL) return "bad number";
        return "";
    }

    inline Output calculate(const Input& in) {
        Output out{};
        long long n = in.number;

        // Проверка простоты + счётчик операций
        out.iterations = 1;
        if (n == 2) {
            out.is_prime = true;
        }
        else if (n % 2 == 0) {
            out.is_prime = false;
        }
        else {
            out.is_prime = true;
            for (long long d = 3; d * d <= n; d += 2) {
                out.iterations++;
                if (n % d == 0) {
                    out.is_prime = false;
                    break;
                }
            }
        }

        // Делители через пары до sqrt(n) — быстро и без зависаний
        std::set<long long> divs;
        divs.insert(1);
        divs.insert(n);
        for (long long d = 2; d * d <= n; d++) {
            out.iterations++;
            if (n % d == 0) {
                divs.insert(d);
                divs.insert(n / d);
            }
        }

        std::string list;
        for (long long d : divs) {
            if (!list.empty()) list += ", ";
            list += std::to_string(d);
        }
        out.divisors = list;

        // Статистика по seq, если передан
        if (!in.seq.empty()) {
            double sum = 0.0;
            for (long long x : in.seq) {
                sum += static_cast<double>(x);
                bool p = (x >= 2);
                for (long long d = 2; d * d <= x && p; d++) {
                    if (x % d == 0) p = false;
                }
                if (p) out.prime_count++;
            }
            out.avg = sum / static_cast<double>(in.seq.size());
        }

        return out;
    }

    inline Input parse(const std::string& body) {
        Input in{};
        auto p = body.find("\"number\"");
        if (p != std::string::npos) {
            auto colon = body.find(':', p);
            if (colon != std::string::npos) {
                try {
                    in.number = std::stoll(body.substr(colon + 1));
                }
                catch (...) {
                    in.number = 0;
                }
            }
        }

        auto mp = body.find("\"method\"");
        if (mp != std::string::npos) {
            auto q1 = body.find(':', mp);
            q1 = (q1 == std::string::npos) ? std::string::npos : body.find('"', q1);
            auto q2 = (q1 == std::string::npos) ? std::string::npos : body.find('"', q1 + 1);
            if (q1 != std::string::npos && q2 != std::string::npos) {
                in.method = body.substr(q1 + 1, q2 - q1 - 1);
            }
        }
        return in;
    }

    inline std::string to_json(const Output& out) {
        JObj o;
        o.num("is_prime", out.is_prime ? 1.0 : 0.0);
        o.num("iterations", static_cast<double>(out.iterations));
        o.str("divisors", out.divisors);
        o.num("prime_count", static_cast<double>(out.prime_count));
        o.num("avg", out.avg);
        return o.str();
    }

} // namespace TaskVariant