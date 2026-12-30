// Ejemplo 7. Heuristica voraz de insercion del mas lejano
import java.util.Arrays;

public class Ej07InsercionLejana {
    static long acumulado;

    static int[] resolver(Instancia p) {
        final int n = p.n;
        int[] sig = new int[n], cerca = new int[n];     // sucesor y distancia al ciclo
        Arrays.setAll(cerca, j -> p.dist(0, j));
        boolean[] dentro = new boolean[n];
        dentro[0] = true;                               // ciclo inicial: 0 -> 0
        acumulado = 0;
        for (int paso = 1; paso < n; paso++) {
            int c = -1;                                 // seleccion: el mas alejado
            for (int j = 0; j < n; j++)
                if (!dentro[j] && (c < 0 || cerca[j] > cerca[c])) c = j;
            int pos = 0, aumento = Comun.INF, i = 0;    // insercion: menor aumento
            do {
                int a = p.dist(i, c) + p.dist(c, sig[i]) - p.dist(i, sig[i]);
                if (a < aumento) { aumento = a; pos = i; }
                i = sig[i];
            } while (i != 0);
            sig[c] = sig[pos];
            sig[pos] = c;
            dentro[c] = true;
            acumulado += aumento;
            for (int j = 0; j < n; j++) cerca[j] = Math.min(cerca[j], p.dist(c, j));
        }
        int[] ruta = new int[n];
        for (int k = 1; k < n; k++) ruta[k] = sig[ruta[k - 1]];
        return ruta;
    }

    public static void main(String[] args) {
        Instancia p = new Instancia(Comun.arg(args, 0, 12), Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = resolver(p);
        t = System.nanoTime() - t;
        System.out.println("Coste acumulado: " + acumulado + "  recalculado: "
                + Comun.coste(p, ruta));
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", t / 1e6);
    }
}
