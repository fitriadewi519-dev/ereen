#include "multilist.h"

void createListDosen(ListDosen &LD) {
    LD.first = Nil;
}

void createListMhs(ListMhs &LM) {
    LM.first = Nil;
    LM.last = Nil;
}

adrDosen alokasiDosen(Dosen x) {
    adrDosen P = new elmDosen;
    P->info = x;
    P->firstRelasi = Nil;
    P->next = Nil;
    return P;
}

adrMhs alokasiMhs(Mahasiswa x) {
    adrMhs P = new elmMhs;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

adrRelasi alokasiRelasi(string nim, string nama) {
    adrRelasi R = new elmRelasi;
    R->info.nim = nim;
    R->info.nama = nama;
    R->next = Nil;
    return R;
}

void dealokasi(adrDosen &P) {
    delete P;
    P = Nil;
}

void dealokasi(adrMhs &P) {
    delete P;
    P = Nil;
}

void dealokasi(adrRelasi &P) {
    delete P;
    P = Nil;
}

adrDosen findDosen(ListDosen LD, string nidn) {
    adrDosen P = LD.first;
    while (P != Nil && P->info.nidn != nidn) {
        P = P->next;
    }
    return P;
}

adrMhs findMhs(ListMhs LM, string nim) {
    adrMhs P = LM.first;
    while (P != Nil && P->info.nim != nim) {
        P = P->next;
    }
    return P;
}

adrDosen findDosenByNama(ListDosen LD, string nama) {
    adrDosen P = LD.first;
    while (P != Nil && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

adrMhs findMhsByNama(ListMhs LM, string nama) {
    adrMhs P = LM.first;
    while (P != Nil && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

adrRelasi findRelasi(adrDosen D, string nama) {
    adrRelasi R = D->firstRelasi;
    while (R != Nil && R->info.nama != nama) {
        R = R->next;
    }
    return R;
}

bool sudahRelasi(adrDosen D, string nama) {
    return findRelasi(D, nama) != Nil;
}

int hitungPembimbing(ListDosen LD, string nama) {
    int jumlah = 0;
    adrDosen D = LD.first;
    while (D != Nil) {
        if (sudahRelasi(D, nama)) {
            jumlah++;
        }
        D = D->next;
    }
    return jumlah;
}

int hitungMahasiswa(adrDosen D) {
    int jumlah = 0;
    adrRelasi R = D->firstRelasi;
    while (R != Nil) {
        jumlah++;
        R = R->next;
    }
    return jumlah;
}

void sisipRelasiTerurut(adrDosen D, string nim, string nama) {
    adrRelasi R = alokasiRelasi(nim, nama);
    if (D->firstRelasi == Nil || nama < D->firstRelasi->info.nama) {
        R->next = D->firstRelasi;
        D->firstRelasi = R;
    } else {
        adrRelasi Q = D->firstRelasi;
        while (Q->next != Nil && Q->next->info.nama < nama) {
            Q = Q->next;
        }
        R->next = Q->next;
        Q->next = R;
    }
}

void hapusSemuaRelasi(adrDosen D) {
    while (D->firstRelasi != Nil) {
        adrRelasi R = D->firstRelasi;
        D->firstRelasi = R->next;
        dealokasi(R);
    }
}

void lepasDosen(ListDosen &LD, adrDosen D) {
    if (LD.first == D) {
        LD.first = D->next;
    } else {
        adrDosen Prec = LD.first;
        while (Prec->next != D) {
            Prec = Prec->next;
        }
        Prec->next = D->next;
    }
    dealokasi(D);
}

void hapusRelasiMhs(ListDosen &LD, string nama) {
    adrDosen D = LD.first;
    while (D != Nil) {
        adrRelasi R = D->firstRelasi;
        adrRelasi Prec = Nil;
        while (R != Nil && R->info.nama != nama) {
            Prec = R;
            R = R->next;
        }
        if (R != Nil) {
            if (Prec == Nil) {
                D->firstRelasi = R->next;
            } else {
                Prec->next = R->next;
            }
            dealokasi(R);
        }
        D = D->next;
    }
}

void lepasMhs(ListMhs &LM, adrMhs M) {
    if (M->prev != Nil) {
        M->prev->next = M->next;
    } else {
        LM.first = M->next;
    }
    if (M->next != Nil) {
        M->next->prev = M->prev;
    } else {
        LM.last = M->prev;
    }
    dealokasi(M);
}

void insertFirstDosen(ListDosen &LD, Dosen x) {
    if (findDosen(LD, x.nidn) != Nil) {
        cout << "NIDN sudah terdaftar" << endl;
    } else if (findDosenByNama(LD, x.nama) != Nil) {
        cout << "Nama dosen sudah terdaftar" << endl;
    } else {
        adrDosen P = alokasiDosen(x);
        P->next = LD.first;
        LD.first = P;
        cout << "Dosen berhasil ditambahkan" << endl;
    }
}

void insertLastMhs(ListMhs &LM, Mahasiswa x) {
    if (findMhs(LM, x.nim) != Nil) {
        cout << "NIM sudah terdaftar" << endl;
    } else if (findMhsByNama(LM, x.nama) != Nil) {
        cout << "Nama mahasiswa sudah terdaftar" << endl;
    } else {
        adrMhs P = alokasiMhs(x);
        if (LM.first == Nil) {
            LM.first = P;
            LM.last = P;
        } else {
            P->prev = LM.last;
            LM.last->next = P;
            LM.last = P;
        }
        cout << "Mahasiswa berhasil ditambahkan" << endl;
    }
}

void tambahRelasi(ListDosen &LD, ListMhs LM, string namaDosen, string namaMhs) {
    adrDosen D = findDosenByNama(LD, namaDosen);
    adrMhs M = findMhsByNama(LM, namaMhs);
    if (D == Nil) {
        cout << "Dosen tidak ditemukan" << endl;
    } else if (M == Nil) {
        cout << "Mahasiswa belum terdaftar di list mahasiswa" << endl;
    } else if (sudahRelasi(D, M->info.nama)) {
        cout << "Relasi sudah ada" << endl;
    } else if (hitungPembimbing(LD, M->info.nama) >= MAX_PEMBIMBING) {
        cout << "Mahasiswa sudah memiliki " << MAX_PEMBIMBING << " pembimbing" << endl;
    } else {
        sisipRelasiTerurut(D, M->info.nim, M->info.nama);
        cout << "Relasi berhasil dibuat" << endl;
    }
}

void deleteDosen(ListDosen &LD, string nama) {
    adrDosen D = findDosenByNama(LD, nama);
    if (D == Nil) {
        cout << "Dosen tidak ditemukan" << endl;
    } else {
        hapusSemuaRelasi(D);
        lepasDosen(LD, D);
        cout << "Dosen berhasil dihapus" << endl;
    }
}

void deleteMhs(ListDosen &LD, ListMhs &LM, string nama) {
    adrMhs M = findMhsByNama(LM, nama);
    if (M == Nil) {
        cout << "Mahasiswa tidak ditemukan" << endl;
    } else {
        hapusRelasiMhs(LD, nama);
        lepasMhs(LM, M);
        cout << "Mahasiswa berhasil dihapus" << endl;
    }
}

void showSemuaDosen(ListDosen LD) {
    cout << "--- DATA DOSEN ---" << endl;
    if (LD.first == Nil) {
        cout << "(belum ada data dosen)" << endl;
    } else {
        adrDosen D = LD.first;
        while (D != Nil) {
            cout << D->info.nidn << " | " << D->info.nama
                 << " | jumlah bimbingan: " << hitungMahasiswa(D) << endl;
            D = D->next;
        }
    }
    cout << endl;
}

void showSemuaMhs(ListMhs LM) {
    cout << "--- DATA MAHASISWA ---" << endl;
    if (LM.first == Nil) {
        cout << "(belum ada data mahasiswa)" << endl;
    } else {
        adrMhs M = LM.first;
        while (M != Nil) {
            cout << M->info.nim << " | " << M->info.nama << " | " << M->info.judulTA << endl;
            M = M->next;
        }
    }
    cout << endl;
}

void showSemuaMhsDenganDosen(ListDosen LD, ListMhs LM) {
    cout << "--- DATA MAHASISWA BESERTA DOSEN ---" << endl;
    if (LM.first == Nil) {
        cout << "(belum ada data mahasiswa)" << endl;
    } else {
        adrMhs M = LM.first;
        while (M != Nil) {
            cout << M->info.nim << " | " << M->info.nama << " | " << M->info.judulTA << endl;
            bool ada = false;
            adrDosen D = LD.first;
            while (D != Nil) {
                if (sudahRelasi(D, M->info.nama)) {
                    cout << "   Pembimbing: " << D->info.nama << endl;
                    ada = true;
                }
                D = D->next;
            }
            if (!ada) {
                cout << "   belum memiliki pembimbing" << endl;
            }
            M = M->next;
        }
    }
    cout << endl;
}

void showMhsByDosen(ListDosen LD, ListMhs LM, string nama) {
    adrDosen D = findDosenByNama(LD, nama);
    if (D == Nil) {
        cout << "Dosen tidak ditemukan" << endl;
    } else if (D->firstRelasi == Nil) {
        cout << "Dosen belum membimbing mahasiswa" << endl;
    } else {
        adrRelasi R = D->firstRelasi;
        while (R != Nil) {
            adrMhs M = findMhsByNama(LM, R->info.nama);
            if (M != Nil) {
                cout << M->info.nim << " | " << M->info.nama << " | " << M->info.judulTA << endl;
            }
            R = R->next;
        }
    }
}

void showDosenByMhs(ListDosen LD, ListMhs LM, string nama) {
    adrMhs M = findMhsByNama(LM, nama);
    if (M == Nil) {
        cout << "Mahasiswa tidak ditemukan" << endl;
    } else {
        bool ada = false;
        adrDosen D = LD.first;
        while (D != Nil) {
            if (sudahRelasi(D, M->info.nama)) {
                cout << D->info.nidn << " | " << D->info.nama << endl;
                ada = true;
            }
            D = D->next;
        }
        if (!ada) {
            cout << "Mahasiswa belum memiliki pembimbing" << endl;
        }
    }
}

void showDosenTerbanyakTersedikit(ListDosen LD) {
    if (LD.first == Nil) {
        cout << "Belum ada data dosen" << endl;
    } else {
        int maks = hitungMahasiswa(LD.first);
        int mini = maks;
        adrDosen D = LD.first->next;
        while (D != Nil) {
            int n = hitungMahasiswa(D);
            if (n > maks) {
                maks = n;
            }
            if (n < mini) {
                mini = n;
            }
            D = D->next;
        }
        cout << "Bimbingan terbanyak (" << maks << " mahasiswa):" << endl;
        D = LD.first;
        while (D != Nil) {
            if (hitungMahasiswa(D) == maks) {
                cout << "   " << D->info.nidn << " | " << D->info.nama << endl;
            }
            D = D->next;
        }
        cout << "Bimbingan tersedikit (" << mini << " mahasiswa):" << endl;
        D = LD.first;
        while (D != Nil) {
            if (hitungMahasiswa(D) == mini) {
                cout << "   " << D->info.nidn << " | " << D->info.nama << endl;
            }
            D = D->next;
        }
    }
}
