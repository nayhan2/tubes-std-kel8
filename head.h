#ifndef HEAD_H_INCLUDED
#define HEAD_H_INCLUDED
#include <iostream>
using namespace std;

struct Topping {
    string namaTopping;
    int jumlah;
};

struct Pesanan {
    int idPesanan;
    string namaPelanggan;
    string status;
};

struct Lapisan {
    string namaLapisan;
};

typedef struct elmTopping *adrTopping;
typedef struct elmPesanan *adrPesanan;
typedef struct elmLapisan *adrLapisan;

struct elmTopping {
    Topping info;
    adrTopping next;
};

struct elmPesanan {
    Pesanan info;
    adrTopping firstTopping;
    adrPesanan next;
};

struct elmLapisan {
    Lapisan info;
    adrLapisan next;
};

struct QueuePesanan {
    adrPesanan head;
    adrPesanan tail;
};

struct StackPizza {
    adrLapisan top;
};

#endif // HEAD_H_INCLUDED
