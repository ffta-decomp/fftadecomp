/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0808A158.c
 * Original SHA-256: c4c696ef420a403c0fa09e107f40abf179bcdb0124904e3d43c1010bcd9103ba
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
// Target: 0x0808A158-0x0808A1E8, 144 complete bytes.
typedef unsigned short u16;

void func_0808A158(u16 *a, int lo, int hi)
{
    int i = lo;
    int j = hi;
    int pivot = a[(j + i) / 2];

    do {
        while (a[i] < pivot)
            i++;
        while (pivot < a[j])
            j--;
        if (i <= j) {
            u16 t = a[i];
            a[i] = a[j];
            a[j] = t;
            i++;
            j--;
        }
    } while (i <= j);
    if (lo < j)
        func_0808A158(a, lo, j);
    if (i < hi)
        func_0808A158(a, i, hi);
}
