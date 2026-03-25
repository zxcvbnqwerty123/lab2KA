#include"Func.h"
#include<string>
Result LinearSearch(const std::string& s, const std::string& x)
{
    Result res = { -1, 0 };
    int n = s.size(), m = x.size();
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m) {
            res.comparisons++;
            if (s[i + j] != x[j]) break;
            j++;
        }
        if (j == m) { res.index = i; return res; }
    }
    return res;
}
int linearSearch(const std::string& s, const std::string& x) {
    int n = s.size(), m = x.size();
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && s[i + j] == x[j]) j++;
        if (j == m) return i;
    }
    return -1;
}
Result BoyerM(const std::string& s, const std::string& x) {
    Result res = { -1, 0 };
    int n = s.size(), m = x.size();
    if (m == 0) return { 0, 0 };

    std::vector<int> badChar(256, -1);
    for (int i = 0; i < m; i++) badChar[(unsigned char)x[i]] = i;

    int i = 0;
    while (i <= (n - m)) {
        int j = m - 1;
        while (j >= 0) {
            res.comparisons++;
            if (x[j] == s[i + j]) j--;
            else break;
        }
        if (j < 0) {
            res.index = i;
            return res;
        }
        else {
            i += std::max(1, j - badChar[(unsigned char)s[i + j]]);
        }
    }
    return res;
}
int BoyerMoore(const std::string& s, const std::string& x) {
    int n = s.size(), m = x.size();
    if (m == 0) return 0;
    std::vector<int> badChar(256, -1);
    for (int i = 0; i < m; i++) badChar[(unsigned char)x[i]] = i;
    int i = 0;
    while (i <= (n - m)) {
        int j = m - 1;
        while (j >= 0 && x[j] == s[i + j]) j--;
        if (j < 0) return i;
        else i += std::max(1, j - badChar[(unsigned char)s[i + j]]);
    }
    return -1;
}
Result KnutMorrisPratt(const std::string& text, const std::string& key) {
    Result res = { -1, 0 };
    int n = text.length(), m = key.length();
    if (m == 0) return { 0, 0 };
    std::vector<int> pi(m, 0);
    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && key[i] != key[j]) {
            j = pi[j - 1];
        }
        if (key[i] == key[j]) {
            j++;
        }
        pi[i] = j;
    }
    int j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != key[j]) {
            res.comparisons++; 
            j = pi[j - 1];
        }
        res.comparisons++; 
        if (text[i] == key[j]) {
            j++;
        }
        if (j == m) {
            res.index = i - m + 1;
            return res;
        }
    }
    return res;
}
int KMP(const std::string& s, const std::string& x) {
    int n = s.length(), m = x.length();
    if (m == 0) return 0;
    std::vector<int> pi(m, 0);
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && x[i] != x[k]) k = pi[k - 1];
        if (x[i] == x[k]) k++;
        pi[i] = k;
    }
    int j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && s[i] != x[j]) j = pi[j - 1];
        if (s[i] == x[j]) j++;
        if (j == m) return i - m + 1;
    }
    return -1;
}
Result RabinKarp(const std::string& text, const std::string& key) {
    Result res = { -1, 0 };
    int n = text.length(), m = key.length();
    if (m == 0) return { 0, 0 };
    const int d = 256, q = 101;
    int h = 1, p = 0, t = 0;
    for (int i = 0; i < m - 1; i++) h = (h * d) % q;
    for (int i = 0; i < m; i++) {
        p = (d * p + key[i]) % q;
        t = (d * t + text[i]) % q;
    }
    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                res.comparisons++; // Сравнение символов при совпадении хэшей
                if (text[i + j] != key[j]) { match = false; break; }
            }
            if (match) { res.index = i; return res; }
        }
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) t += q;
        }
    }
    return res;
}
int RabeenKarp(const std::string& text, const std::string& key) {
    int n = text.length(), m = key.length();
    if (m == 0) return 0;
    const int d = 256, q = 101;
    int h = 1, p = 0, t = 0;
    for (int i = 0; i < m - 1; i++) h = (h * d) % q;
    for (int i = 0; i < m; i++) {
        p = (d * p + key[i]) % q;
        t = (d * t + text[i]) % q;
    }
    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            int j = 0;
            while (j < m && text[i + j] == key[j]) j++;
            if (j == m) return i;
        }
        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) t += q;
        }
    }
    return -1;
}
void Task1() {
    std::ofstream out("table_1.txt");
    out << "   | Примеры (Текст / Подстрока)  | Линейный | Б.-Мура | КМП | Р.-Карпа | Комментарии" << std::endl;
    out << std::string(115, '-') << std::endl;

    auto processRow = [&](int id, std::string file, std::string comment) {
        auto data = readData(file);
        std::string display = data.first + " / " + data.second;

        out << std::left << std::setw(2) << id << " | " << std::setw(28) << display << " | "
            << std::setw(8) << LinearSearch(data.first, data.second).comparisons << " | "
            << std::setw(7) << BoyerM(data.first, data.second).comparisons << " | "
            << std::setw(3) << KnutMorrisPratt(data.first, data.second).comparisons << " | "
            << std::setw(8) << RabinKarp(data.first, data.second).comparisons << " | "
            << comment << std::endl;
        };

    processRow(1, "linear_good.txt", "Лучший случай: образец в начале строки");
    processRow(2, "linear_bad.txt", "Худший случай: много частичных совпадений (префикс-суффикс)");
    processRow(3, "bm_good.txt", "Лучший случай: символы образца редко встречаются в тексте");
    processRow(4, "bm_bad.txt", "Худший случай: алфавит из одного символа (эвристика неэффективна)");
    processRow(5, "kmp_good.txt", "Периодическая строка: префикс-функция оптимальна");
    processRow(6, "kmp_bad.txt", "Много откатов по префикс-функции при частичных совпадениях");
    processRow(7, "rk_good.txt", "Хеш-функция работает эффективно, коллизий нет");
    processRow(8, "rk_bad.txt", "Множественные коллизии хешей: много ложных срабатываний");

    out.close();
    std::cout << "Первая таблица успешно сохранена в table_1.txt" << std::endl;
}
void Task2() {
    const int SIZE = 100000000;
    std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    std::string longStr; longStr.reserve(SIZE);

    std::mt19937 gen(1337);
    std::uniform_int_distribution<> dis(0, charset.size() - 1);
    for (int i = 0; i < SIZE - 10; i++) longStr += charset[dis(gen)];

    std::string pattern = "UniqueKey9";
    longStr += pattern; // Единственное вхождение в конце

    std::ofstream f("long_string.txt");
    f << longStr;
    f.close();

    auto measureTime = [&](auto func) {
        double totalTime = 0;
        for (int i = 0; i < 10; i++) { // 10 замеров для усреднения
            auto start = std::chrono::high_resolution_clock::now();
            func(longStr, pattern);
            auto end = std::chrono::high_resolution_clock::now();
            totalTime += std::chrono::duration<double>(end - start).count();
        }
        return totalTime / 10.0;
        };

    std::ofstream out("table_2.txt");
    auto printTimeRow = [&](std::string name, double time) {
        std::cout << "| " << std::left << std::setw(20) << name << " | " << std::fixed << std::setprecision(6) << time << " |" << std::endl;
        out << "| " << std::left << std::setw(20) << name << " | " << time << " |" << std::endl;
        };
    std::cout << "\nТаблица 2. Время работы, сек." << std::endl;
    std::cout << "------------------------------------------" << std::endl;
    printTimeRow("Линейный", measureTime(linearSearch));
    printTimeRow("Бойера-Мура", measureTime(BoyerMoore));
    printTimeRow("Кнута-Морриса-Пратта", measureTime(KMP));
    printTimeRow("Карпа-Рабина", measureTime(RabeenKarp));
    std::cout << "------------------------------------------" << std::endl;
    out.close();
}
std::pair<std::string, std::string> readData(std::string filename) {
    std::ifstream in(filename);
    std::string s, p;
    if (in.is_open()) {
        std::getline(in, s); // Первая строка - текст
        std::getline(in, p); // Вторая строка - подстрока
    }
    return { s, p };
}