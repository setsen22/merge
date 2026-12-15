#include "sort.h"
#include <string.h>

/*
 * Нийлүүлэн эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
 */
#define CUTOFF 10

/*
 * Нэрээр өсөх дарааллаар жишнэ.
 * a-ийн нэр түрүүлж байвал 1, тэнцүү бол 0,
 * b-ийн нэр түрүүлж байвал -1 буцаана.
 */
int nereer(const Student *a, const Student *b)
{
    int result = strcmp(a->name, b->name);

    if (result < 0)
        return 1;
    if (result > 0)
        return -1;
    return 0;
}

/*
 * Насаар өсөх дарааллаар жишнэ.
 */
int nasaar(const Student *a, const Student *b)
{
    if (a->age < b->age)
        return 1;
    if (a->age > b->age)
        return -1;
    return 0;
}

/*
 * Голчоор өсөх дарааллаар жишнэ.
 */
int golchoor(const Student *a, const Student *b)
{
    if (a->gpa < b->gpa)
        return 1;
    if (a->gpa > b->gpa)
        return -1;
    return 0;
}

/*
 * a хүснэгтийн [lo; hi] завсрыг оруулан эрэмбэлнэ.
 */
void insertion_sort(Student a[],
                    int lo, int hi,
                    int (*less)(const Student *, const Student *))
{
    for (int i = lo + 1; i <= hi; i++) {
        Student current = a[i];
        int j = i - 1;

        while (j >= lo && less(&current, &a[j]) > 0) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = current;
    }
}

/*
 * Эрэмбэлэгдсэн [lo; mid] болон [mid+1; hi] хэсгийг нийлүүлнэ.
 */
void merge(Student a[],
           Student aux[],
           int lo,
           int mid,
           int hi,
           int (*less)(const Student *, const Student *))
{
    for (int i = lo; i <= hi; i++)
        aux[i] = a[i];

    int left = lo;
    int right = mid + 1;

    for (int i = lo; i <= hi; i++) {
        if (left > mid) {
            a[i] = aux[right++];
        } else if (right > hi) {
            a[i] = aux[left++];
        } else if (less(&aux[left], &aux[right]) >= 0) {
            /* Тэнцүү үед зүүн талын элементийг эхэлж авна. */
            a[i] = aux[left++];
        } else {
            a[i] = aux[right++];
        }
    }
}

/*
 * Нийлүүлэн эрэмбэлнэ.
 * hi - lo <= CUTOFF үед оруулан эрэмбэлэх аргыг хэрэглэнэ.
 */
void mergesort(Student a[],
               Student aux[],
               int lo,
               int hi,
               int (*less)(const Student *, const Student *))
{
    if (lo >= hi)
        return;

    if (hi - lo <= CUTOFF) {
        insertion_sort(a, lo, hi, less);
        return;
    }

    int mid = lo + (hi - lo) / 2;

    mergesort(a, aux, lo, mid, less);
    mergesort(a, aux, mid + 1, hi, less);

    /* Хоёр хэсэг аль хэдийн зөв дараалалтай бол merge алгасна. */
    if (less(&a[mid], &a[mid + 1]) >= 0)
        return;

    merge(a, aux, lo, mid, hi, less);
}
