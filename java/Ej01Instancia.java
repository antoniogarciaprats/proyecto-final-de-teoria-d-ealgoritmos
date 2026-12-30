// Ejemplo 1. Instancias reproducibles y validacion de rutas
import java.util.stream.IntStream;

public class Ej01Instancia {
    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 6), semilla = Comun.arg(args, 1, 7);

        Azar g = new Azar(1);                  // prueba de conformidad del generador
        for (int i = 0; i < 9999; i++) g.siguiente();
        System.out.println("Valor 10000 de MINSTD: " + g.siguiente());

        Instancia p = new Instancia(n, semilla);
        System.out.println("Instancia n=" + n + " semilla=" + semilla);
        for (int i = 0; i < n; i++) Comun.f("  punto %2d: (%4d, %4d)%n", i, p.x[i], p.y[i]);

        System.out.println("Matriz de distancias:");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) Comun.f("%6d", p.dist(i, j));
            System.out.println();
        }

        int[] ruta = IntStream.range(0, n).toArray();              // 0, 1, ..., n-1
        System.out.println("Ruta: " + Comun.texto(ruta));
        System.out.println("Coste: " + Comun.coste(p, ruta) + "  valida: "
                + (Comun.valida(n, ruta) ? "si" : "no"));
        ruta[n - 1] = 0;                       // error deliberado: repite el deposito
        System.out.println("Ruta alterada valida: "
                + (Comun.valida(n, ruta) ? "si" : "no"));
    }
}
