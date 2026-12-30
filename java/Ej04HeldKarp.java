// Ejemplo 4. Programacion dinamica de Bellman-Held-Karp
import java.util.Arrays;

public class Ej04HeldKarp {
    /** T[S*m + j]: camino minimo 0 -> ... -> j+1 que visita justo los clientes de S. */
    static int[] resolver(Instancia p) {
        final int m = p.n - 1, total = 1 << m;
        final int[] T = new int[Math.multiplyExact(total, m)];
        Arrays.fill(T, Comun.INF);

        for (int S = 1; S < total; S++) {
            for (int j = 0; j < m; j++) {
                if ((S >> j & 1) == 0) continue;
                int R = S ^ (1 << j);                         // S sin j
                int mejor = R == 0 ? p.dist(0, j + 1) : Comun.INF;
                int fila = R * m;
                for (int k = 0; k < m; k++)
                    if ((R >> k & 1) != 0) {
                        int c = T[fila + k] + p.dist(k + 1, j + 1);
                        if (c < mejor) mejor = c;
                    }
                T[S * m + j] = mejor;
            }
        }

        // Cierre del ciclo y reconstruccion hacia atras, sin tabla de padres
        int S = total - 1, ultimo = 0;
        for (int j = 1; j < m; j++)
            if (T[S * m + j] + p.dist(j + 1, 0) < T[S * m + ultimo] + p.dist(ultimo + 1, 0))
                ultimo = j;
        int[] ruta = new int[p.n];
        for (int pos = m; pos >= 1; pos--) {
            ruta[pos] = ultimo + 1;
            int R = S ^ (1 << ultimo), objetivo = T[S * m + ultimo];
            for (int k = 0; R != 0 && k < m; k++)
                if ((R >> k & 1) != 0
                        && T[R * m + k] + p.dist(k + 1, ultimo + 1) == objetivo) {
                    ultimo = k;
                    break;
                }
            S = R;
        }
        return ruta;
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 14);
        Instancia p = new Instancia(n, Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = resolver(p);
        t = System.nanoTime() - t;
        long celdas = (long) (n - 1) << (n - 1);
        System.out.println("Tabla: " + celdas + " celdas, " + celdas * 4 + " bytes");
        System.out.println("Coste optimo: " + Comun.coste(p, ruta));
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", t / 1e6);
    }
}
