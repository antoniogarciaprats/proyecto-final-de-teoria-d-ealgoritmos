// Ejemplo 12. Reparto con flota de capacidad limitada: solucion exacta
import java.util.Arrays;

public class Ej12CvrpExacto {
    public static void main(String[] args) {
        final int INF = Comun.INF;
        int n = Comun.arg(args, 0, 11), semilla = Comun.arg(args, 1, 5);
        int Q = Comun.arg(args, 2, 20), m = n - 1, total = 1 << m;
        Instancia p = new Instancia(n, semilla);
        int[] dem = Comun.crearDemandas(n, semilla, 1, 9);
        long t = System.nanoTime();

        // Fase 1: Held-Karp para TODOS los subconjuntos; ciclo[S] = mejor vuelta
        int[] T = new int[total * m], ciclo = new int[total], carga = new int[total];
        Arrays.fill(ciclo, INF);
        for (int S = 1; S < total; S++)
            for (int j = 0; j < m; j++) {
                if ((S >> j & 1) == 0) continue;
                int R = S ^ (1 << j), c = R != 0 ? INF : p.dist(0, j + 1);
                carga[S] = carga[R] + dem[j + 1];
                for (int k = 0; k < m; k++)
                    if ((R >> k & 1) != 0)
                        c = Math.min(c, T[R * m + k] + p.dist(k + 1, j + 1));
                T[S * m + j] = c;
                ciclo[S] = Math.min(ciclo[S], c + p.dist(j + 1, 0));
            }

        // Fase 2: F[S] = coste minimo de atender S con camiones de capacidad Q
        int[] F = new int[total], corte = new int[total];
        long probados = 0;
        for (int S = 1; S < total; S++) {
            int bajo = Integer.lowestOneBit(S);           // cliente de menor indice
            F[S] = INF;
            for (int A = S; A != 0; A = (A - 1) & S) {    // submascaras no vacias
                if ((A & bajo) == 0) continue;            // no repetir particiones
                probados++;
                if (carga[A] > Q || F[S ^ A] == INF) continue;
                if (ciclo[A] + F[S ^ A] < F[S]) {
                    F[S] = ciclo[A] + F[S ^ A];
                    corte[S] = A;
                }
            }
        }

        Comun.f("Clientes: %d  capacidad: %d  demanda total: %d%n", m, Q, carga[total - 1]);
        Comun.f("Subconjuntos probados: %d%n", probados);
        Comun.f("Coste optimo de la flota: %d%n", F[total - 1]);
        int camion = 1;
        for (int S = total - 1; S != 0 && F[S] < INF; S ^= corte[S]) {
            int A = corte[S];
            Comun.f("Camion %d: carga %2d, distancia %4d, clientes", camion++, carga[A],
                    ciclo[A]);
            for (int j = 0; j < m; j++) if ((A >> j & 1) != 0) Comun.f(" %d", j + 1);
            System.out.println();
        }
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
