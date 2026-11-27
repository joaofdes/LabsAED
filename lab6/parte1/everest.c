/******************************************************************************
 * AED - Lab 06 - Parte 1 (1.1 e 1.3)
 *
 * everest(1)    = 1
 * everest(2n)   = 2 everest(n)
 * everest(2n+1) = 2n + 1 + 2 everest(n) + everest(n)/n
 *
 * Problema: a recorrencia tem uma divisao por n -> nao se pode aplicar
 * "mod p" diretamente (divisao nao e compativel com aritmetica modular).
 *
 * Forma fechada: seja f(n) = everest(n)/n.
 *   f(1)    = 1
 *   f(2n)   = 2 everest(n) / 2n                         = f(n)
 *   f(2n+1) = [ (2n+1) + 2n f(n) + f(n) ] / (2n+1)
 *           = [ (2n+1) + (2n+1) f(n) ] / (2n+1)        = 1 + f(n)
 * Ou seja: bit menos significativo 0 -> f nao muda; bit 1 -> f soma 1.
 * Logo f(n) = numero de bits a 1 de n (popcount), e
 *
 *           everest(n) = n * popcount(n)      (inteiro, como afirmado)
 *
 * Resultado mod p: (a*b) mod p = [(a mod p)(b mod p)] mod p  (Nota 1).
 * Produto feito em long long para evitar overflow intermedio (p <= INT_MAX).
 ******************************************************************************/
#include <stdio.h>
#include <stdlib.h>

int everest(int N, int p)
{
    int bits = 0;
    unsigned int n = (unsigned int) N;

    if (N < 1 || p < 1)
        return -1;                      /* fora do dominio */

    /* conta bits a 1 de N: um passo por bit -> O(log N) */
    while (n != 0) {
        bits += n & 1u;
        n >>= 1;
    }

    /* everest(N) mod p = [(N mod p) * (bits mod p)] mod p */
    return (int) (((long long) (N % p) * (bits % p)) % p);
}


/******************************************************************************
 * 1.3 - S(N) = sum_{i=1}^{N} everest(i)^2  (mod p)
 *
 * everest(i)^2 = i^2 * popcount(i)^2, logo basta conhecer popcount(i) para
 * cada i. Chamar everest(i, p) dentro do ciclo custaria O(log i) por termo
 * -> O(N log N). Em vez disso o popcount e' atualizado incrementalmente:
 *
 *   ao passar de i-1 para i, os z bits a 0 no fim de i (trailing zeros) eram
 *   1s em i-1 e o bit seguinte passa de 0 a 1, logo
 *
 *        popcount(i) = popcount(i-1) + 1 - tz(i)
 *
 * Calcular tz(i) custa tz(i)+1 passos, mas metade dos i tem tz=0, um quarto
 * tem tz=1, ...: a soma total e' < 2N -> O(1) amortizado por termo, O(N) no
 * total, com memoria O(1) (sem tabelas).
 *
 * Cada termo: [(i mod p) * (popcount mod p)]^2 mod p; somas e produtos em
 * long long e reduzidos mod p a cada passo (Nota 1) -> nunca ha' overflow.
 ******************************************************************************/
int sum_everest_squares(int N, int p)
{
    long long i, e, sum = 0;
    int bits = 0;                       /* popcount(0) = 0 */
    unsigned int t;

    if (N < 1 || p < 1)
        return -1;                      /* fora do dominio */

    for (i = 1; i <= N; i++) {          /* long long: i <= INT_MAX sem overflow */
        /* tz(i): numero de zeros no fim de i */
        for (t = (unsigned int) i; (t & 1u) == 0; t >>= 1)
            bits--;
        bits++;                         /* popcount(i) = popcount(i-1)+1-tz(i) */

        e = ((i % p) * (bits % p)) % p; /* everest(i) mod p        */
        sum = (sum + e * e) % p;        /* acumula everest(i)^2    */
    }
    return (int) sum;
}

#ifdef TEST
/* referencia: recorrencia original, exata em long long (N pequeno) */
static long long everest_ref(long long n)
{
    long long e;
    if (n == 1) return 1;
    e = everest_ref(n / 2);
    if (n % 2 == 0) return 2 * e;
    return n + 2 * e + e / (n / 2);     /* 2k+1 + 2e(k) + e(k)/k, k = n/2 */
}

int main(int argc, char *argv[])
{
    int n, ps[] = {2, 7, 1000, 1000000007};
    unsigned k;

    if (argc == 3) {
        printf("everest = %d\n", everest(atoi(argv[1]), atoi(argv[2])));
        printf("S       = %d\n", sum_everest_squares(atoi(argv[1]), atoi(argv[2])));
        return 0;
    }
    for (n = 1; n <= 100000; n++)
        for (k = 0; k < sizeof ps / sizeof ps[0]; k++)
            if (everest(n, ps[k]) != everest_ref(n) % ps[k]) {
                printf("FALHA n=%d p=%d\n", n, ps[k]);
                return 1;
            }
    printf("OK everest 1..100000\n");

    /* S(N) contra a soma direta dos everest_ref(i)^2 (exata enquanto cabe) */
    {
        long long acc = 0;
        for (n = 1; n <= 20000; n++) {
            long long e = everest_ref(n) % 1000000007LL;
            acc = (acc + e * e) % 1000000007LL;
            for (k = 0; k < sizeof ps / sizeof ps[0]; k++) {
                long long ref = 0, j;
                if (ps[k] == 1000000007) ref = acc;
                else if (n <= 2000) {
                    for (j = 1; j <= n; j++) {
                        long long x = everest_ref(j) % ps[k];
                        ref = (ref + x * x) % ps[k];
                    }
                } else continue;
                if (sum_everest_squares(n, ps[k]) != ref) {
                    printf("FALHA S n=%d p=%d\n", n, ps[k]);
                    return 1;
                }
            }
        }
    }
    printf("OK S 1..20000\n");
    printf("everest(2147483647, 1000000007) = %d\n",
           everest(2147483647, 1000000007));
    return 0;
}
#endif
