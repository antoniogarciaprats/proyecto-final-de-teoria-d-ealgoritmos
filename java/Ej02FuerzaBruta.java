// Ejemplo 2. Fuerza bruta: evalua las (n-1)! rutas posibles
import java.util.Arrays;

public class Ej02FuerzaBruta {
    static long evaluadas;

    private static void cambiar(int[] v, int a, int b) {
        int t = v[a];
        v[a] = v[b];
        v[b] = t;
    }

    /** Siguiente permutacion lexicografica de v[1..]; false si era la ultima. */
    static boolean siguientePermutacion(int[] v) {
        int i = v.length - 2;
        while (i >= 1 && v[i] >= v[i + 1]) i--;        // 1. pivote
        if (i < 1) return false;
        int j = v.length - 1;
        while (v[j] <= v[i]) j--;                      // 2. sucesor del pivote
        cambiar(v, i, j);                              // 3. intercambio
        for (int a = i + 1, b = v.length - 1; a < b; a++, b--)
            cambiar(v, a, b);                          // 4. invertir el sufijo
        return true;
    }

    static int[] resolver(Instancia p) {
        int[] v = new int[p.n];
        Arrays.setAll(v, i -> i);                      // v[0] = 0 queda fijo
        int[] mejorRuta = v.clone();
        long mejor = Comun.INF;
        evaluadas = 0;
        do {
            long c = Comun.coste(p, v);
            evaluadas++;
            if (c < mejor) {
                mejor = c;
                mejorRuta = v.clone();
            }
        } while (siguientePermutacion(v));
        return mejorRuta;
    }

    public static void main(String[] args) {
        Instancia p = new Instancia(Comun.arg(args, 0, 9), Comun.arg(args, 1, 7));
        long t = System.nanoTime();
        int[] ruta = resolver(p);
        t = System.nanoTime() - t;
        System.out.println("Rutas evaluadas: " + evaluadas);
        System.out.println("Coste optimo: " + Comun.coste(p, ruta));
        System.out.println("Ruta: " + Comun.texto(ruta));
        Comun.f("Tiempo: %.3f ms%n", t / 1e6);
    }
}
