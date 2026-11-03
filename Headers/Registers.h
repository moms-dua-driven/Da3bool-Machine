#pragma once

#include <bits/stdc++.h>
using namespace std;

class Registers {
private:
    int const n=16;
    uint8_t reg[n];

public:
    Registers()// to initialize each reg by # (# means that the reg of index i is empty)
    {
        for (int i=0;i<n;i++) {
            reg[i]='#';
        }
    }
    uint8_t read(int index) const  {
        if (index>=0 and index < n) {
            return reg[index];
        }
        else {
            cout<<"OUT OF BOUNDARY\n";
            return 0;
        }
    }

    void write(int index, uint8_t value) {
        if (index>=0 and index < n) {
            reg[index]=value;
        }
        else {
            cout<<"OUT OF BOUNDARY\n";
        }
    }
    void clear() {
        for (int i=0;i<16;i++) {
            reg[i]='#';// # means that the reg of index i is empty
        }
    }
};
