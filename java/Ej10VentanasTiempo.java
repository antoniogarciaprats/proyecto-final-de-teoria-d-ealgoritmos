// Ejemplo 10. Ruta con ventanas de tiempo: programacion dinamica (S, j)
import java.util.Arrays;

public class Ej10VentanasTiempo {
    static final int SERVICIO = 10, INF = Comun.INF;   // minutos de descarga

    record Ventana(int abre, int cierra) { }

    /** Ventanas alrededor de una ruta de referencia, para garantizar factibilidad. */
    static Ventana[] crearVentanas(Instancia p, int semilla) {
        int[] ref = Comun.vecinoDesde(p, 0);
        Azar g = new Azar(semilla + 2000);
        Ventana[] v = new Ventana[p.n];
        v[0] = new Ventana(0, INF);
        int t = 0;
        for (int k = 1; k < p.n; k++) {
            t += p.dist(ref[k - 1], ref[k]);
            int abre = Math.max(0, t - g.entre(0, 80));
            v[ref[k]] = new Ventana(abre, t + g.entre(50, 600));
            t += SERVICIO;
        }
        return v;
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 12), semilla = Comun.arg(args, 1, 5), m = n - 1;
        Instancia p = new Instancia(n, semilla);
        Ventana[] v = crearVentanas(p, semilla);
        long reloj = System.nanoTime();

        // T[S][j]: instante mas temprano de INICIO de servicio en j+1 tras servir S
        int total = 1 << m;
        int[][] T = new int[total][m];
        long factibles = 0;
        for (int S = 0; S < total; S++) {
            Arrays.fill(T[S], INF);
            for (int j = 0; j < m; j++) {
                if ((S >> j & 1) == 0) continue;
                int R = S ^ (1 << j), llegada = R != 0 ? INF : p.dist(0, j + 1);
                for (int k = 0; k < m; k++)
                    if ((R >> k & 1) != 0 && T[R][k] < INF)
                        llegada = Math.min(llegada, T[R][k] + SERVICIO + p.dist(k + 1, j + 1));
                if (llegada > v[j + 1].cierra) continue;       // fuera de ventana
                T[S][j] = Math.max(llegada, v[j + 1].abre);    // espera si es pronto
                factibles++;
            }
        }

        int fin = INF, ultimo = 0;
        for (int j = 0; j < m; j++) {
            int t = T[total - 1][j];
            if (t < INF && t + SERVICIO + p.dist(j + 1, 0) < fin) {
                fin = t + SERVICIO + p.dist(j + 1, 0);
                ultimo = j;
            }
        }
        Comun.f("Estados factibles: %d de %d%n", factibles, (long) m << (m - 1));
        if (fin == INF) {
            System.out.println("No existe ninguna ruta que respete las ventanas");
        } else {
            int[] ruta = new int[n];
            int S = total - 1;
            for (int pos = m; pos >= 1; pos--) {               // marcha atras
                ruta[pos] = ultimo + 1;
                int R = S ^ (1 << ultimo), siguiente = -1, mejor = INF;
                for (int k = 0; k < m; k++)
                    if ((R >> k & 1) != 0 && T[R][k] < INF) {
                        int t = T[R][k] + SERVICIO + p.dist(k + 1, ultimo + 1);
                        if (t < mejor) { mejor = t; siguiente = k; }
                    }
                S = R;
                ultimo = siguiente;
            }
            System.out.println("Regreso al deposito: " + fin);
            System.out.println("Ruta: " + Comun.texto(ruta));
            System.out.println("cliente  ventana        llega  espera  inicia");
            int t = -SERVICIO;
            for (int k = 1; k < n; k++) {
                int j = ruta[k], llega = t + SERVICIO + p.dist(ruta[k - 1], j);
                t = Math.max(llega, v[j].abre());
                Comun.f("%7d  [%4d, %4d]  %5d  %6d  %6d%n", j, v[j].abre(), v[j].cierra(),
                        llega, t - llega, t);
            }
        }
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - reloj) / 1e6);
    }
}
