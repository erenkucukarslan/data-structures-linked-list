/*
 * EHB208E – Data Structures and Programming
 * Student: Eren Kucukarslan
 * Number: 040220640
 *
 * EHB208E – Linked List Uygulamasý
 * Amaç:
 *  (a) input.txt dosyasýndan iki sýralý linked list (A ve B) oluþturmak
 *  (b) Yeni node oluþturmadan (in-place) bu iki listeyi tek bir sýralý liste haline getirmek
 *
 * Kullaným:
 *  - input.txt çalýþma dizininde bulunmalýdýr.
 *  - 1. satýr: Liste A, 2. satýr: Liste B. Deðerler virgülle ayrýlmýþ integer'lardan oluþur.
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

 /*  Veri Yapýsý  */

  /* Her node bir integer data ve bir next pointer içerir. */
struct Node {
    int data;
    struct Node* next;
};

/*  Yardýmcý fonksiyonlar  */

/* Yeni bir node oluþturur. malloc baþarýsýz olursa program sonlanýr. */
static struct Node* MakeNode(int value) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = value;
    n->next = NULL;
    return n;
}

/* Verilen deðeri listenin sonuna ekler. head ve tail pointer'larý güncel tutulur. */
static void AppendNode(struct Node** head, struct Node** tail, int value) {
    struct Node* node = MakeNode(value);
    if (*tail) {
        (*tail)->next = node;
        *tail = node;
    }
    else {
        *head = *tail = node;
    }
}

/* Bir satýrdaki integer deðerleri okuyarak baðlý liste oluþturur.
 * Virgül ve boþluk karakterleri ayýrýcý olarak kabul edilir.
 */
static struct Node* BuildListFromLine(const char* line) {
    struct Node* head = NULL, * tail = NULL;
    const char* p = line;

    while (*p) {
        while (*p && (isspace((unsigned char)*p) || *p == ',')) p++;
        if (!*p) break;

        char* endptr = NULL;
        long val = strtol(p, &endptr, 10);
        if (p == endptr) {  // geçersiz karakter varsa atla
            while (*p && *p != ',' && !isspace((unsigned char)*p)) p++;
            continue;
        }
        AppendNode(&head, &tail, (int)val);
        p = endptr;
    }
    return head;
}

/* input.txt dosyasýnýn ilk iki satýrýný okur.
 * Ýlk satýr liste A, ikinci satýr liste B olarak iþlenir.
 */
static int ReadTwoLists(const char* filename, struct Node** A, struct Node** B) {
    FILE* fp = fopen(filename, "r");
    if (!fp) { perror("input.txt"); return 0; }

    char buf[1024];
    if (!fgets(buf, sizeof(buf), fp)) { fclose(fp); return 0; }
    *A = BuildListFromLine(buf);

    if (!fgets(buf, sizeof(buf), fp)) { fclose(fp); return 0; }
    *B = BuildListFromLine(buf);

    fclose(fp);
    return 1;
}

/*  In-place merge  */

 /* A ve B sýralý listelerini yeni node oluþturmadan birleþtirir.
 * Sadece mevcut node'larýn next pointer baðlantýlarý deðiþtirilir.
 * Ýki yardýmcý pointer kullanýlýr: r (son eklenen), s (seçilen node).
 */
static struct Node* MergeInPlace(struct Node* A, struct Node* B) {
    if (!A) return B;
    if (!B) return A;

    struct Node* head, * r, * s;

    // ilk node'u küçük deðere göre seç
    if (A->data <= B->data) { head = r = A; A = A->next; }
    else { head = r = B; B = B->next; }

    // her adýmda küçük olan node'u r->next'e baðla
    while (A && B) {
        if (A->data <= B->data) { s = A; A = A->next; }
        else { s = B; B = B->next; }
        r->next = s;
        r = s;
    }

    // kalan kýsmý sona ekle
    r->next = (A ? A : B);
    return head;
}


/* Listedeki deðerleri virgülle ayrýlmýþ þekilde yazar. */
static void DisplayListCsv(const struct Node* head) {
    const struct Node* p = head;
    while (p) {
        printf("%d", p->data);
        if (p->next) printf(",");
        p = p->next;
    }
    printf("\n");
}

/* Listenin tüm node'larýný bellekten temizler. */
static void FreeList(struct Node* head) {
    while (head) {
        struct Node* nx = head->next;
        free(head);
        head = nx;
    }
}

/*  Main  */

 /* (a) A ve B listelerini dosyadan okur.
 * (b) Listeleri in-place olarak birleþtirir ve sonucu ekrana yazar.
 */
int main(void) {
    struct Node* A = NULL, * B = NULL;

    if (!ReadTwoLists("input.txt", &A, &B)) {
        fprintf(stderr, "Error: input.txt could not be read or has wrong format.\n");
        return EXIT_FAILURE;
    }

    struct Node* merged = MergeInPlace(A, B);
    DisplayListCsv(merged);

    FreeList(merged);
    return EXIT_SUCCESS;
}
