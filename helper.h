#pragma once
#include "struktur.h"

string kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

string rapikan(string s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string bacaBaris(string pertanyaan) {
    cout << pertanyaan;
    string s;
    if (!getline(cin, s)) {
        cout << endl << "Input berakhir." << endl;
        exit(0);
    }
    return rapikan(s);
}

int bacaInt(string pertanyaan) {
    while (true) {
        string s = bacaBaris(pertanyaan);
        bool valid = !s.empty() && s.size() <= 9;
        for (size_t i = 0; i < s.size() && valid; i++)
            if (!isdigit((unsigned char)s[i])) valid = false;
        if (valid) return atoi(s.c_str());
        cout << "Input harus berupa angka. Silakan coba lagi." << endl;
    }
}

bool bacaYa(string pertanyaan) {
    while (true) {
        string s = kecil(bacaBaris(pertanyaan + " (y/n): "));
        if (s == "y") return true;
        if (s == "n") return false;
        cout << "Jawab dengan y atau n." << endl;
    }
}