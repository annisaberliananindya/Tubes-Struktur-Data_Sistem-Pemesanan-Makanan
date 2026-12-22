#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

struct Menu {
    string nama;      
    string kategori; 
    int harga;      
    Menu* next;      
};

struct Item {
    string namaMenu; 
    int harga;        
    int jumlah;     
    Item* next;      
};

struct Pesanan {
    int id;           
    string pelanggan;
    int meja;         
    string status;    
    Item* item;       
    Pesanan* next;   
};

struct Node {
    Pesanan* data;
    Node* next;
};

Menu* headMenu = NULL;        
Pesanan* headPesanan = NULL; 
Node* front = NULL;          
Node* rear = NULL;          
Node* topRiwayat = NULL;     
int idBerikut = 1;        
