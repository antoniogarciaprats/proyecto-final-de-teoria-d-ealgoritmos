// Ejemplo 3. Vuelta atras con tres niveles de poda
import java.util.Comparator;
import java.util.stream.IntStream;

public class Ej03Backtracking {
    enum Poda { SIN_PODA, COSTE_PARCIAL, COTA_INFERIOR }

    private final Instancia p;
    private final Poda poda;
    private final int[][] orden;             // vecinos de cada punto, por cercania
    private final int[] minimo;              // arista mas barata que toca cada punto
    private final boolean[] visto;
    private final int[] parcial;
    private int[] mejorRuta;
    long mejor = Comun.INF, nodos;

    Ej03Backtracking(Instancia p, Poda poda) {
        this.p = p;
        this.poda = poda;
        orden = new int[p.n][];
        minimo = new int[p.n];
        visto = new boolean[p.n];
        parcial = new int[p.n];
        for (int i = 0; i < p.n; i++) {
            final int origen = i;
            orden[i] = IntStream.range(0, p.n).filter(j -> j != origen).boxed()
                    .sorted(Comparator.comparingInt(j -> p.dist(origen, j)))
                    .mapToInt(Integer::intValue).toArray();
            minimo[i] = p.dist(i, orden[i][0]);
        }
    }

    int[] resolver() {
        visto[0] = true;                                    // parcial[0] = 0
        explorar(1, 0, IntStream.of(minimo).asLongStream().sum());
        return mejorRuta;
    }

    private void explorar(int nivel, long coste, long resto) {
        int actual = parcial[nivel - 1];
        nodos++;
        if (nivel == p.n) {                                 // ruta completa: cerrar
            long total = coste + p.dist(actual, 0);
            if (total < mejor) {
                mejor = total;
                mejorRuta = parcial.clone();
            }
            return;
        }
        if (poda == Poda.COSTE_PARCIAL && coste >= mejor) return;
        if (poda == Poda.COTA_INFERIOR && coste + resto >= mejor) return;
        for (int j : orden[actual]) {
            if (visto[j]) continue;
            visto[j] = true;                                // decidir
            parcial[nivel] = j;
            explorar(nivel + 1, coste + p.dist(actual, j), resto - minimo[actual]);
            visto[j] = false;                               // deshacer
        }
    }

    static int[] resolver(Instancia p) {
        return new Ej03Backtracking(p, Poda.COTA_INFERIOR).resolver();
    }

    public static void main(String[] args) {
        Instancia p = new Instancia(Comun.arg(args, 0, 10), Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = null;
        for (Poda poda : Poda.values()) {
            Ej03Backtracking b = new Ej03Backtracking(p, poda);
            ruta = b.resolver();
            Comun.f("%-14s coste %d  nodos %d%n",
                    poda.name().toLowerCase().replace('_', ' '), b.mejor, b.nodos);
        }
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
