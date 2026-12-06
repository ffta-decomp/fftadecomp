/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08089BA4.c
 * Original SHA-256: da9b16c6b74a0db0849bcd74ea7093b4ee3dcef9e020e2ab38667ea368a322b4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08089BA4: 168 bytes. Sort bytes by their low seven bits. */
void func_08089BA4(unsigned char *values, int first, int last)
{
    int left = first;
    int right = last;
    int pivot = values[(right + left) / 2] & 0x7f;
    unsigned char temporary;

    do {
        while ((values[left] & 0x7f) < pivot)
            left++;
        while (pivot < (values[right] & 0x7f))
            right--;
        if (left <= right) {
            temporary = values[left];
            values[left] = values[right];
            values[right] = temporary;
            left++;
            right--;
        }
    } while (left <= right);

    if (first < right)
        func_08089BA4(values, first, right);
    if (left < last)
        func_08089BA4(values, left, last);
}
