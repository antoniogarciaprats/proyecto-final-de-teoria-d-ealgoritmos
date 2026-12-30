// Ejemplo 11. Asignacion de conductores a rutas con incompatibilidades
import java.util.Arrays;

public class Ej11Asignacion {
    private static final int INF = Comun.INF;
    private final int n;
    private final int[][] c;                       // INF = pareja vetada
    private final int[] minimo, actual;
    private final boolean[] ocupada;
    int mejor = INF;
    int[] optima;
    long nodos;

    Ej11Asignacion(int n, int semilla) {
        this.n = n;
        c = new int[n][n];
        minimo = new int[n];
        actual = new int[n];
        ocupada = new boolean[n];
        Azar g = new Azar(semilla);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int coste = g.entre(10, 99);
                boolean veto = g.siguiente() % 5 == 0;
                c[i][j] = veto && i != j ? INF : coste;        // diagonal factible
            }
            minimo[i] = Arrays.stream(c[i]).min().getAsInt();
        }
    }

    /** Tecnica 1: vuelta atras. 'resto' = suma de minimos de filas pendientes. */
    int vueltaAtras() {
        explorar(0, 0, Arrays.stream(minimo).sum());
        return mejor;
    }

    private void explorar(int i, int acumulado, int resto) {
        nodos++;
        if (acumulado + resto >= mejor) return;
        if (i == n) {
            mejor = acumulado;
            optima = actual.clone();
            return;
        }
        for (int j = 0; j < n; j++) {
            if (ocupada[j] || c[i][j] == INF) continue;
            ocupada[j] = true;
            actual[i] = j;
            explorar(i + 1, acumulado + c[i][j], resto - minimo[i]);
            ocupada[j] = false;
        }
    }

    /** Tecnica 2: T[S] = coste minimo de cubrir S con los |S| primeros conductores. */
    int dinamica() {
        int[] T = new int[1 << n];
        Arrays.fill(T, INF);
        T[0] = 0;
        for (int S = 1; S < T.length; S++) {
            int i = Integer.bitCount(S) - 1;
            for (int j = 0; j < n; j++) {
                if ((S >> j & 1) == 0 || c[i][j] == INF) continue;
                int previo = T[S ^ (1 << j)];
                if (previo < INF) T[S] = Math.min(T[S], previo + c[i][j]);
            }
        }
        return T[T.length - 1];
    }

    /** Tecnica 3: cada conductor toma la ruta libre y compatible mas barata. */
    int voraz() {
        boolean[] usada = new boolean[n];
        int total = 0;
        for (int[] fila : c) {
            int k = -1;
            for (int j = 0; j < n; j++)
                if (!usada[j] && fila[j] < INF && (k < 0 || fila[j] < fila[k])) k = j;
            if (k < 0) return INF;                             // callejon sin salida
            usada[k] = true;
            total += fila[k];
        }
        return total;
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 12);
        Ej11Asignacion a = new Ej11Asignacion(n, Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int mejor = a.vueltaAtras(), v = a.voraz();
        Comun.f("Vuelta atras:          %d  (nodos %d)%n", mejor, a.nodos);
        Comun.f("Programacion dinamica: %d  (estados %d)%n", a.dinamica(), 1L << n);
        if (v == INF) Comun.f("Voraz:                 sin solucion%n");
        else Comun.f("Voraz:                 %d  (%.1f %% peor)%n", v,
                100.0 * (v - mejor) / mejor);
        StringBuilder s = new StringBuilder("Asignacion optima:");
        for (int i = 0; i < n; i++) s.append(' ').append(i).append("->").append(a.optima[i]);
        System.out.println(s);
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
