#include "flight.h"

void createListJadwal(listJadwal &LJ) {
    LJ.first = NIL;
}

adr_jadwalP createElemenJadwal(infotypeJadwal x) {
    adr_jadwalP p = new elemenJadwal;
    p->info = x;
    p->next = NIL;
    return p;
}

void insertLastJ(listJadwal &LJ, adr_jadwalP p) {
    if (LJ.first == NIL) {
        LJ.first = p;
    } else {
        adr_jadwalP q = LJ.first;
        while (q->next != NIL) {
            q = q->next;
        }
        q->next = p;
    }
}

void showJadwal(listJadwal LJ) {
    adr_jadwalP p = LJ.first;
    while (p != NIL) {
        cout << "Kode: " << p->info.kode << endl;
        cout << "Jenis: " << p->info.jenis << endl;
        cout << "Tanggal: " << p->info.tanggal << endl;
        cout << "Waktu: " << p->info.waktu << endl;
        cout << "Asal: " << p->info.asal << endl;
        cout << "Tujuan: " << p->info.tujuan << endl;
        cout << "Kapasitas: " << p->info.kapasitas << endl;
        cout << endl;
        p = p->next;
    }
}

void deleteFirstJ(listJadwal &LJ, adr_jadwalP &p) {
    if (LJ.first == NIL) {
        p = NIL;
    } else {
        p = LJ.first;
        LJ.first = p->next;
        p->next = NIL;
    }
}

adr_jadwalP SearchJ(listJadwal LJ, string dari, string ke, string tanggal) {
    adr_jadwalP p = LJ.first;
    while (p != NIL) {
        if (p->info.asal == dari && p->info.tujuan == ke && p->info.tanggal == tanggal) {
            return p;
        }
        p = p->next;
    }
    return NIL;
}

void createListPenumpang(listPenumpang &LP) {
    LP.first = NIL;
}

adr_penumpangP createElemenPenumpang(infotypePenumpang x) {
    adr_penumpangP p = new elemenPenumpang;
    p->info = x;
    p->jadwalP = NIL;
    p->next = NIL;
    return p;
}

void insertLastP(listPenumpang &LP, adr_penumpangP p) {
    if (LP.first == NIL) {
        LP.first = p;
    } else {
        adr_penumpangP q = LP.first;
        while (q->next != NIL) {
            q = q->next;
        }
        q->next = p;
    }
}

void booking(listPenumpang &LP, infotypePenumpang x, listJadwal LJ, string dari, string ke, string tanggal) {
    adr_jadwalP j = SearchJ(LJ, dari, ke, tanggal);
    if (j == NIL) {
        cout << "Jadwal penerbangan tidak ditemukan, booking gagal." << endl;
    } else {
        adr_penumpangP p = createElemenPenumpang(x);
        p->jadwalP = j;
        insertLastP(LP, p);
    }
}

void showPenumpang(listPenumpang LP) {
    adr_penumpangP p = LP.first;
    while (p != NIL) {
        cout << "Nama: " << p->info.nama << endl;
        cout << "NIK: " << p->info.nik << endl;
        cout << "Jenis Kelamin: " << p->info.jk << endl;
        cout << "Usia: " << p->info.usia << endl;
        if (p->jadwalP != NIL) {
            cout << "Kode: " << p->jadwalP->info.kode << endl;
        } else {
            cout << "Kode: -" << endl;
        }
        cout << endl;
        p = p->next;
    }
}

void reschedule(listPenumpang &LP, listJadwal LJ, string NIK, string newDari, string newKe, string newTanggal) {
    adr_penumpangP p = LP.first;
    while (p != NIL && p->info.nik != NIK) {
        p = p->next;
    }
    if (p == NIL) {
        cout << "Penumpang dengan NIK tersebut tidak ditemukan." << endl;
        return;
    }
    adr_jadwalP j = SearchJ(LJ, newDari, newKe, newTanggal);
    if (j != NIL) {
        p->jadwalP = j;
    } else {
        cout << "Jadwal baru tidak tersedia, reschedule dibatalkan." << endl;
    }
}

void showAllListPenumpang(listJadwal LJ, listPenumpang LP, string kode) {
    adr_jadwalP j = LJ.first;
    while (j != NIL && j->info.kode != kode) {
        j = j->next;
    }
    if (j == NIL) {
        cout << "Kode penerbangan tidak ditemukan." << endl;
        return;
    }
    int total = 0;
    adr_penumpangP p = LP.first;
    while (p != NIL) {
        if (p->jadwalP == j) {
            total++;
        }
        p = p->next;
    }
    if (total == 0) {
        cout << "Tidak ada penumpang pada penerbangan tersebut." << endl;
        return;
    }
    cout << "=================PENUMPANG=================" << endl;
    p = LP.first;
    while (p != NIL) {
        if (p->jadwalP == j) {
            cout << "Nama: " << p->info.nama << endl;
            cout << "NIK: " << p->info.nik << endl;
            cout << endl;
        }
        p = p->next;
    }
    cout << "Total Penumpang : " << total << endl;
    cout << "==========================================" << endl;
}
