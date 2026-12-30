// Ejemplo 5. Ramificacion y poda: cota por arbol minimo y penalizaciones
import java.util.Arrays;
import java.util.PriorityQueue;

public class Ej05RamificacionPoda {
    /** Nodo vivo: cota inferior, coste acumulado, orden de creacion y ruta parcial. */
    record Nodo(int cota, int coste, long id, byte[] ruta) implements Comparable<Nodo> {
        @Override public int compareTo(Nodo o) {
            if (cota != o.cota) return Integer.compare(cota, o.cota);
            if (ruta.length != o.ruta.length) return o.ruta.length - ruta.length;
            return Long.compare(id, o.id);
        }
    }

    static long generados;
    static int vivos, cotaRaiz;

    /** Prim sobre los m primeros puntos de vs; grado (opcional) acumula grados. */
    static int arbolMinimo(int[] w, int n, int[] vs, int m, int[] grado) {
        int[] cerca = new int[m], padre = new int[m];
        boolean[] dentro = new boolean[m];
        Arrays.fill(cerca, Comun.INF);
        cerca[0] = 0;
        int total = 0;
        for (int k = 0; k < m; k++) {
            int u = -1;
            for (int j = 0; j < m; j++)
                if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
            dentro[u] = true;
            total += cerca[u];
            if (grado != null && k > 0) { grado[vs[u]]++; grado[vs[padre[u]]]++; }
            int fila = vs[u] * n;
            for (int j = 0; j < m; j++) {
                int c = w[fila + vs[j]];
                if (!dentro[j] && c < cerca[j]) { cerca[j] = c; padre[j] = u; }
            }
        }
        return total;
    }

    /** Escribe en w los pesos d(i,j) + pi_i + pi_j y devuelve 2 * suma(pi). */
    private static int pesar(Instancia p, int[] pi, int[] w) {
        int n = p.n, suma = 0;
        for (int i = 0; i < n; i++) {
            suma += 2 * pi[i];
            for (int j = 0; j < n; j++)
                w[i * n + j] = i == j ? 0 : p.dist(i, j) + pi[i] + pi[j];
        }
        return suma;
    }

    /** Ascenso de subgradiente sobre 1-arboles (Held y Karp). */
    static int penalizar(Instancia p, int superior, int iteraciones, int[] w) {
        int n = p.n, sinMejora = 0, mejor = -Comun.INF;
        int[] pi = new int[n], mejorPi = new int[n], vs = new int[n - 1];
        Arrays.setAll(vs, i -> i + 1);
        double lambda = 1.0;
        for (int it = 0; it <= iteraciones; it++) {
            int suma = pesar(p, pi, w);
            int[] grado = new int[n];
            int total = arbolMinimo(w, n, vs, n - 1, grado) - suma;
            int a = -1, b = -1;                   // dos aristas mas baratas de 0
            for (int j = 1; j < n; j++) {
                if (a < 0 || w[j] < w[a]) { b = a; a = j; }
                else if (b < 0 || w[j] < w[b]) b = j;
            }
            total += w[a] + w[b];
            grado[0] = 2; grado[a]++; grado[b]++;
            if (total > mejor) {
                mejor = total;
                sinMejora = 0;
                mejorPi = pi.clone();
            } else if (++sinMejora == 10) { lambda /= 2; sinMejora = 0; }
            int norma = 0;
            for (int g : grado) norma += (g - 2) * (g - 2);
            if (norma == 0) break;                // el 1-arbol ya es una ruta
            double paso = lambda * (1.02 * superior - total) / norma;
            for (int i = 0; i < n; i++)
                pi[i] += (int) Math.floor(paso * (grado[i] - 2) + 0.5);
        }
        cotaRaiz = mejor;
        return pesar(p, mejorPi, w);
    }

    static int[] resolver(Instancia p, int iteraciones) {
        int n = p.n;
        int[] ruta = Comun.vecinoDesde(p, 0);             // primera solucion factible
        int[] w = new int[n * n], vs = new int[n];
        int superior = (int) Comun.coste(p, ruta);
        int extra = penalizar(p, superior, iteraciones, w);
        int mejor = superior + extra;                     // coste en la escala de w
        PriorityQueue<Nodo> q = new PriorityQueue<>();
        q.add(new Nodo(cotaRaiz + extra, 0, 0, new byte[] { 0 }));  // cota heredable
        generados = vivos = 1;

        while (!q.isEmpty()) {
            Nodo x = q.poll();
            if (x.cota >= mejor) break;                   // ningun vivo puede mejorar
            int nivel = x.ruta.length, actual = x.ruta[nivel - 1];
            boolean[] visto = new boolean[n];
            for (byte v : x.ruta) visto[v] = true;
            for (int j = 1; j < n; j++) {
                if (visto[j]) continue;
                generados++;
                int coste = x.coste + w[actual * n + j];
                if (nivel == n - 1) {                     // hoja: cerrar el ciclo
                    if (coste + w[j * n] < mejor) {
                        mejor = coste + w[j * n];
                        for (int k = 0; k < nivel; k++) ruta[k] = x.ruta[k];
                        ruta[nivel] = j;
                    }
                    continue;
                }
                int m = 0, vuelta = Comun.INF;            // arista de regreso minima
                vs[m++] = j;
                for (int k = 1; k < n; k++)
                    if (!visto[k] && k != j) {
                        vs[m++] = k;
                        vuelta = Math.min(vuelta, w[k * n]);
                    }
                int cota = Math.max(x.cota, coste + arbolMinimo(w, n, vs, m, null) + vuelta);
                if (cota >= mejor) continue;              // poda
                byte[] r = Arrays.copyOf(x.ruta, nivel + 1);
                r[nivel] = (byte) j;
                q.add(new Nodo(cota, coste, generados, r));
            }
            vivos = Math.max(vivos, q.size());
        }
        return ruta;
    }

    static int[] resolver(Instancia p) { return resolver(p, 100); }

    public static void main(String[] args) {
        Instancia p = new Instancia(Comun.arg(args, 0, 12), Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = null;
        for (int it = 0; it <= 100; it += 100) {
            ruta = resolver(p, it);
            Comun.f("Iteraciones %3d: coste %d, cota raiz %d, generados %d, vivos %d%n",
                    it, Comun.coste(p, ruta), cotaRaiz, generados, vivos);
        }
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
