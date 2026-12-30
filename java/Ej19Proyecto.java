// Ejemplo 19. Proyecto integrador: un programa, ocho algoritmos, salida CSV
// Uso: java Ej19Proyecto <algoritmo> <n> <semilla> <repeticiones> <calentamiento_ms>
import java.util.Arrays;
import java.util.Map;
import java.util.function.Function;

public class Ej19Proyecto {
    static final Map<String, Function<Instancia, int[]>> TABLA = Map.of(
            "fb", Ej02FuerzaBruta::resolver,
            "bt", Ej03Backtracking::resolver,
            "pd", Ej04HeldKarp::resolver,
            "rp", Ej05RamificacionPoda::resolver,
            "vp", Ej06VecinoProximo::resolver,
            "il", Ej07InsercionLejana::resolver,
            "2opt", Ej08DosOpt::resolver,
            "mst", Ej09AproximacionMst::resolver);

    public static void main(String[] args) {
        String clave = args.length > 0 ? args[0] : "pd";
        int n = Comun.arg(args, 1, 12), semilla = Comun.arg(args, 2, 7);
        int reps = Comun.arg(args, 3, 5);
        long calentar = Comun.arg(args, 4, 200) * 1_000_000L;
        Function<Instancia, int[]> f = TABLA.get(clave);
        if (f == null || n < 4 || reps < 1) {
            System.err.println("Uso: java Ej19Proyecto fb|bt|pd|rp|vp|il|2opt|mst "
                    + "n>=4 semilla reps ms");
            System.exit(1);
        }

        Instancia p = new Instancia(n, semilla);
        int[] ruta = null;
        long inicio = System.nanoTime();
        while (System.nanoTime() - inicio < calentar) ruta = f.apply(p);
        long[] t = new long[reps];
        for (int r = 0; r < reps; r++) {
            long t0 = System.nanoTime();
            ruta = f.apply(p);
            t[r] = System.nanoTime() - t0;
        }
        if (!Comun.valida(n, ruta)) throw new IllegalStateException("Solucion incoherente");
        Arrays.sort(t);
        System.out.println(String.join(",", "Java", clave, "" + n, "" + semilla,
                "" + Comun.coste(p, ruta), "" + t[reps / 2], "" + t[0],
                "" + Comun.memoriaPicoKb()));
    }
}
