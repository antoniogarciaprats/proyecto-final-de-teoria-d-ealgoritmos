// Ejemplo 9. 2-aproximacion basada en el arbol de recubrimiento minimo
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;

public class Ej09AproximacionMst {
    static long pesoMst;

    static int[] resolver(Instancia p) {
        final int n = p.n;
        int[] padre = new int[n], cerca = new int[n];
        boolean[] dentro = new boolean[n];
        Arrays.setAll(cerca, j -> p.dist(0, j));
        dentro[0] = true;
        pesoMst = 0;
        for (int k = 1; k < n; k++) {                      // Prim en O(n^2)
            int u = -1;
            for (int j = 0; j < n; j++)
                if (!dentro[j] && (u < 0 || cerca[j] < cerca[u])) u = j;
            dentro[u] = true;
            pesoMst += cerca[u];
            for (int j = 0; j < n; j++)
                if (!dentro[j] && p.dist(u, j) < cerca[j]) {
                    cerca[j] = p.dist(u, j);
                    padre[j] = u;
                }
        }
        // Recorrido en preorden: los hijos se apilan de mayor a menor indice
        int[] ruta = new int[n];
        int pos = 0;
        Deque<Integer> pila = new ArrayDeque<>();
        pila.push(0);
        while (!pila.isEmpty()) {
            int u = pila.pop();
            ruta[pos++] = u;
            for (int j = n - 1; j >= 1; j--) if (padre[j] == u) pila.push(j);
        }
        return ruta;
    }

    public static void main(String[] args) {
        Instancia p = new Instancia(Comun.arg(args, 0, 12), Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = resolver(p);
        t = System.nanoTime() - t;
        long c = Comun.coste(p, ruta);
        Comun.f("Peso del arbol: %d  (cota inferior del optimo)%n", pesoMst);
        Comun.f("Coste de la ruta: %d  (%.3f veces el arbol)%n", c, (double) c / pesoMst);
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", t / 1e6);
    }
}
