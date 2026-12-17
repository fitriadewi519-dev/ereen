#include "flight.h"

int main() {
    listJadwal LJ;
    listPenumpang LP;
    infotypeJadwal j;
    infotypePenumpang x;
    adr_jadwalP pj;
    string dari, ke, tanggal, kode, nik;

    createListJadwal(LJ);

    cout << "Input Penerbangan" << endl;
    for (int i = 1; i <= 4; i++) {
        cout << "Data ke-" << i << endl;
        cout << "Kode: ";
        getline(cin, j.kode);
        cout << "Jenis: ";
        getline(cin, j.jenis);
        cout << "Tanggal: ";
        getline(cin, j.tanggal);
        cout << "Waktu: ";
        getline(cin, j.waktu);
        cout << "Asal: ";
        getline(cin, j.asal);
        cout << "Tujuan: ";
        getline(cin, j.tujuan);
        cout << "Kapasitas: ";
        cin >> j.kapasitas;
        cin.ignore();
        cout << endl;
        pj = createElemenJadwal(j);
        insertLastJ(LJ, pj);
    }

    cout << "=================JADWAL=================" << endl;
    showJadwal(LJ);
    cout << "=======================================" << endl << endl;

    createListPenumpang(LP);

    cout << "Input Jadwal" << endl;
    for (int i = 1; i <= 6; i++) {
        cout << "Data ke-" << i << endl;
        cout << "Nama: ";
        getline(cin, x.nama);
        cout << "NIK: ";
        getline(cin, x.nik);
        cout << "Jenis Kelamin: ";
        getline(cin, x.jk);
        cout << "Usia: ";
        cin >> x.usia;
        cin.ignore();
        cout << "Asal Penerbangan: ";
        getline(cin, dari);
        cout << "Tujuan Penerbangan: ";
        getline(cin, ke);
        cout << "Tanggal Penerbangan: ";
        getline(cin, tanggal);
        cout << endl;
        booking(LP, x, LJ, dari, ke, tanggal);
    }

    cout << "=================PENUMPANG=================" << endl;
    showPenumpang(LP);
    cout << "==========================================" << endl << endl;

    cout << "Tampilkan Penumpang Berdasarkan Kode Penerbangan" << endl;
    cout << "Kode: ";
    getline(cin, kode);
    showAllListPenumpang(LJ, LP, kode);
    cout << endl;

    cout << "Reschedule" << endl;
    cout << "NIK: ";
    getline(cin, nik);
    cout << "Asal: ";
    getline(cin, dari);
    cout << "Tujuan: ";
    getline(cin, ke);
    cout << "Tanggal: ";
    getline(cin, tanggal);
    reschedule(LP, LJ, nik, dari, ke, tanggal);
    cout << endl;

    cout << "Tampilkan Penumpang Berdasarkan Kode Penerbangan" << endl;
    cout << "Kode: ";
    getline(cin, kode);
    showAllListPenumpang(LJ, LP, kode);

    return 0;
}
