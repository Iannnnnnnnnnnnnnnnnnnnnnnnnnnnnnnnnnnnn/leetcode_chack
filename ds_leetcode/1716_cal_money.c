int totalMoney(int n) {
    //1 + 2 + 3 + 4 + 5 + 6 + 7 = 28
    //complete week are 28 + (28 + 7) + (28+ 7 + 7) ... = 28*c  c*(0 +(7*(c - 1)))/2
    //incomplete weekday are (1 + c) + (2 + c) + ... = c*i + (1 + i)*i/2
    return 28*(n/7) + 7*(n/7)*(n/7 - 1)/2 + (n%7)*(n%7 + 1)/2 +(n%7)*(n/7);
}