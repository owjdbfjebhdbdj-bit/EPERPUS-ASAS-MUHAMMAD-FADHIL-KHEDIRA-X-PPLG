#include <stdio.h>
#include <stdbool.h>

char judul[10][30];
char penulis[10][30];
bool dipinjam[10];
bool ada[10];

bool cekNomor(int no) {
    if (no < 1 || no > 10 || ada[no - 1] == false) {
        printf("Error: buku tidak ditemukan!\n");
        return false;
    }
    return true;
}

void tampilMenu() {
    printf("\n=== E-PERPUS ===\n");
    printf("1. Tambah data buku\n");
    printf("2. Tampilkan data buku\n");
    printf("3. Ubah data buku\n");
    printf("4. Hapus data buku\n");
    printf("5. Peminjaman buku\n");
    printf("6. Pengembalian buku\n");
    printf("0. Keluar\n");
    printf("Pilih menu: ");
}

void tambahBuku() {
    int i;
    bool penuh = true;

    for (i = 0; i < 10; i++) {
        if (ada[i] == false) {
            printf("Judul buku (tanpa spasi, pakai _): ");
            scanf("%29s", judul[i]);
            printf("Penulis (tanpa spasi, pakai _)   : ");
            scanf("%29s", penulis[i]);
            dipinjam[i] = false;
            ada[i] = true;
            printf("Buku berhasil ditambahkan.\n");
            penuh = false;
            break;
        }
    }

    if (penuh == true) {
        printf("Kapasitas penuh!\n");
    }
}

void tampilkanBuku() {
    int i;
    int jumlah = 0;

    printf("\nNo | Judul | Penulis | Status\n");
    for (i = 0; i < 10; i++) {
        if (ada[i] == false) {
            continue;
        }
        printf("%d | %s | %s | ", i + 1, judul[i], penulis[i]);
        if (dipinjam[i] == true) {
            printf("Dipinjam\n");
        } else {
            printf("Tersedia\n");
        }
        jumlah = jumlah + 1;
    }

    if (jumlah == 0) {
        printf("Belum ada data buku.\n");
    }
}

void ubahBuku() {
    int no;

    printf("Nomor buku yang diubah: ");
    scanf("%d", &no);

    if (cekNomor(no) == true) {
        printf("Judul baru (tanpa spasi, pakai _)   : ");
        scanf("%29s", judul[no - 1]);
        printf("Penulis baru (tanpa spasi, pakai _) : ");
        scanf("%29s", penulis[no - 1]);
        printf("Data buku berhasil diubah.\n");
    }
}

void hapusBuku() {
    int no;

    printf("Nomor buku yang dihapus: ");
    scanf("%d", &no);

    if (cekNomor(no) == true) {
        if (dipinjam[no - 1] == true) {
            printf("Peringatan: buku sedang Dipinjam, kembalikan dulu!\n");
        } else {
            ada[no - 1] = false;
            printf("Buku berhasil dihapus.\n");
        }
    }
}

void pinjamBuku() {
    int no;

    printf("Nomor buku yang dipinjam: ");
    scanf("%d", &no);

    if (cekNomor(no) == true) {
        if (dipinjam[no - 1] == true) {
            printf("Buku tidak dapat dipinjam (sedang Dipinjam).\n");
        } else {
            dipinjam[no - 1] = true;
            printf("Peminjaman berhasil.\n");
        }
    }
}

void kembalikanBuku() {
    int no;

    printf("Nomor buku yang dikembalikan: ");
    scanf("%d", &no);

    if (cekNomor(no) == true) {
        if (dipinjam[no - 1] == false) {
            printf("Buku tidak sedang dipinjam.\n");
        } else {
            dipinjam[no - 1] = false;
            printf("Pengembalian berhasil.\n");
        }
    }
}

int main() {
    int pilihan;
    int i;

    for (i = 0; i < 10; i++) {
        ada[i] = false;
        dipinjam[i] = false;
    }

    do {
        tampilMenu();
        scanf("%d", &pilihan);

        while (pilihan < 0 || pilihan > 6) {
            printf("Pilihan tidak valid! Masukkan angka 0 - 6: ");
            scanf("%d", &pilihan);
        }

        if (pilihan == 1) {
            tambahBuku();
        } else if (pilihan == 2) {
            tampilkanBuku();
        } else if (pilihan == 3) {
            ubahBuku();
        } else if (pilihan == 4) {
            hapusBuku();
        } else if (pilihan == 5) {
            pinjamBuku();
        } else if (pilihan == 6) {
            kembalikanBuku();
        } else if (pilihan == 0) {
            printf("Terima kasih.\n");
        }
    } while (pilihan != 0);

    return 0;
}