// Ejemplo 6. Heuristica voraz del vecino mas proximo con arranque multiple
public class Ej06VecinoProximo {
    static int[] resolver(Instancia p) { return Comun.vecinoDesde(p, 0); }

    /** Gira el ciclo para que comience en el deposito (no altera su coste). */
    static int[] girar(int[] r) {
        int k = 0;
        while (r[k] != 0) k++;
        int[] s = new int[r.length];
        System.arraycopy(r, k, s, 0, r.length - k);
        System.arraycopy(r, 0, s, r.length - k, k);
        return s;
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 12);
        Instancia p = new Instancia(n, Comun.arg(args, 1, 7));
        long t = System.nanoTime(), minimo = Comun.INF, maximo = 0, suma = 0;
        int origen = 0;
        int[] mejor = null;
        System.out.println("Desde el deposito: " + Comun.coste(p, resolver(p)));
        for (int s = 0; s < n; s++) {
            int[] r = Comun.vecinoDesde(p, s);
            long c = Comun.coste(p, r);
            suma += c;
            maximo = Math.max(maximo, c);
            if (c < minimo) { minimo = c; origen = s; mejor = r; }
        }
        Comun.f("Arranque multiple: mejor %d (origen %d), peor %d, media %.1f%n",
                minimo, origen, maximo, (double) suma / n);
        System.out.println("Ruta: " + Comun.texto(girar(mejor)));
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
