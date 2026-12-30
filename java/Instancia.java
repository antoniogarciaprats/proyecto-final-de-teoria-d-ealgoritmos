// Instancia.java - Puntos y matriz de distancias

/** Instancia del problema: el punto 0 es el deposito. */
final class Instancia {
    final int n;
    final int[] x, y;
    private final int[] d;                       // matriz n x n aplanada por filas

    Instancia(int n, int semilla) {
        this.n = n;
        x = new int[n];
        y = new int[n];
        d = new int[Math.multiplyExact(n, n)];
        Azar g = new Azar(semilla);
        for (int i = 0; i < n; i++) {
            x[i] = g.entre(0, 1000);
            y[i] = g.entre(0, 1000);
        }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                double dx = x[i] - x[j], dy = y[i] - y[j];
                d[i * n + j] = (int) (Math.sqrt(dx * dx + dy * dy) + 0.5);
            }
    }

    int dist(int i, int j) { return d[i * n + j]; }
}
