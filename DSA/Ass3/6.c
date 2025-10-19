void addCompact(Term a[], Term b[], Term c[]) {
    if (a[0].row != b[0].row || a[0].col != b[0].col) {
        printf("Addition not possible: dimensions mismatch\n");
        c[0].val = 0;
        return;
    }

    int i = 1, j = 1, k = 1;
    int totalA = a[0].val, totalB = b[0].val;

    while (i <= totalA && j <= totalB) {
        // Compare row, col positions
        if (a[i].row < b[j].row || (a[i].row == b[j].row && a[i].col < b[j].col)) {
            c[k++] = a[i++];
        } else if (b[j].row < a[i].row || (b[j].row == a[i].row && b[j].col < a[i].col)) {
            c[k++] = b[j++];
        } else { // same position
            c[k] = a[i];
            c[k].val = a[i].val + b[j].val;
            if (c[k].val != 0) k++; // only store non-zero
            i++; j++;
        }
    }

    // Copy remaining terms
    while (i <= totalA) c[k++] = a[i++];
    while (j <= totalB) c[k++] = b[j++];

    // Fill metadata
    c[0].row = a[0].row;
    c[0].col = a[0].col;
    c[0].val = k - 1;
}
