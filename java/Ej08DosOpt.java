// Ejemplo 8. Mejora local 2-opt sobre la ruta del vecino mas proximo
public class Ej08DosOpt {
    static int pasadas, movimientos;

    static int[] resolver(Instancia p) {
        final int n = p.n;
        int[] r = Comun.vecinoDesde(p, 0);
        pasadas = movimientos = 0;
        boolean mejora = true;
        while (mejora) {
            mejora = false;
            pasadas++;
            for (int i = 0; i < n - 2; i++)
                for (int j = i + 2; j < n; j++) {
                    if (i == 0 && j == n - 1) continue;        // aristas contiguas
                    int a = r[i], b = r[i + 1], c = r[j], d = r[(j + 1) % n];
                    if (p.dist(a, c) + p.dist(b, d) >= p.dist(a, b) + p.dist(c, d)) continue;
                    for (int x = i + 1, y = j; x < y; x++, y--) {   // invertir
                        int t = r[x];
                        r[x] = r[y];
                        r[y] = t;
                    }
                    movimientos++;
                    mejora = true;
                }
        }
        return r;
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 60);
        Instancia p = new Instancia(n, Comun.arg(args, 1, 7));
        long inicial = Comun.coste(p, Comun.vecinoDesde(p, 0));
        long t = System.nanoTime();
        int[] ruta = resolver(p);
        t = System.nanoTime() - t;
        long c = Comun.coste(p, ruta);
        Comun.f("Vecino mas proximo: %d%n", inicial);
        Comun.f("Tras 2-opt: %d  (%.2f %% menos)%n", c, 100.0 * (inicial - c) / inicial);
        Comun.f("Pasadas: %d  movimientos: %d%n", pasadas, movimientos);
        Comun.f("Comprobacion: %s%n", Comun.valida(n, ruta) ? "correcta" : "ERROR");
        Comun.f("Tiempo: %.3f ms%n", t / 1e6);
    }
}
