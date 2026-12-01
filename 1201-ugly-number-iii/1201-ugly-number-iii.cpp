class Solution {
public:
    long long gcd(long long x, long long y) {
        while (y) {
            long long t = x % y;
            x = y;
            y = t;
        }
        return x;
    }

    long long lcm(long long x, long long y) {
        return x / gcd(x, y) * y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        //brute force algo
        // int cnt = 0;
        // for(long long i=1; ;i++){
        //     if(i%a==0 || i%b==0 || i%c==0){
        //         cnt++;
        //         if(cnt == n){
        //             return i;
        //         }
        //     }
        // }

        long long ab = lcm(a,b);
        long long bc = lcm(b,c);
        long long ac = lcm(a,c);
        long long abc = lcm(ab,c);

        long long low = 1,high = 2000000000;

        while(low < high){
            long long mid = (low+high)/2;

            long long cnt = mid/a + mid/b + mid/c - mid/ab - mid/bc - mid/ac + mid/abc;

            if(cnt >=n){
                high =mid;
            }
            else{
                low =mid+1;
            }
        }      

        return low;  
    }
};