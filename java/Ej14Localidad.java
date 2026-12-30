// Ejemplo 14. Localidad de memoria: recorrer una matriz por filas o por columnas
public class Ej14Localidad {
    static long porFilas(int[] M, int n) {
        long s = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) s += M[i * n + j];
        return s;
    }

    static long porColumnas(int[] M, int n) {
        long s = 0;
        for (int j = 0; j < n; j++)
            for (int i = 0; i < n; i++) s += M[i * n + j];
        return s;
    }

    public static void main(String[] args) {
        int maximo = Comun.arg(args, 0, 4096);
        System.out.println("    n   ns/elem filas   ns/elem columnas   cociente");
        for (int n = 256; n <= maximo; n *= 2) {
            int total = n * n;
            int[] M = new int[total];
            for (int k = 0; k < total; k++) M[k] = k % 1000;
            double filas = 1e18, columnas = 1e18;
            long s1 = 0, s2 = 0;
            for (int r = 0; r < 25; r++) {        // las primeras vueltas calientan el JIT
                long t0 = System.nanoTime();
                s1 = porFilas(M, n);
                long t1 = System.nanoTime();
                s2 = porColumnas(M, n);
                long t2 = System.nanoTime();
                filas = Math.min(filas, t1 - t0);
                columnas = Math.min(columnas, t2 - t1);
            }
            Comun.f("%5d   %13.3f   %16.3f   %8.1f%s%n", n, filas / total, columnas / total,
                    columnas / filas, s1 == s2 ? "" : "  ERROR");
        }
    }
}
