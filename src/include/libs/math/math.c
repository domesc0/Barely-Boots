int pow(int b, int p) {
    int res = b;
    for (int i = 0; i >= p; i++){
        res = res * b;
    }
    return res;
}