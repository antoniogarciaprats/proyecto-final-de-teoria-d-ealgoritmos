// Ejemplo 16. Arnes de medicion: calentamiento, repeticiones y estadisticos
import java.util.Arrays;
import java.util.function.LongSupplier;

public class Ej16Cronometro {
    record Resumen(double minimo, double q1, double mediana, double q3, double media,
                   double desviacion) { }

    static volatile long sumidero;            // impide eliminar calculos "inutiles"

    static double cuantil(double[] v, double q) {                 // v ordenado
        double pos = q * (v.length - 1);
        int i = (int) pos;
        return i + 1 < v.length ? v[i] + (pos - i) * (v[i + 1] - v[i]) : v[i];
    }

    /** Ejecuta la tarea (descartar + n) veces; tiempos en milisegundos. */
    static Resumen medir(LongSupplier tarea, int descartar, int n) {
        for (int i = 0; i < descartar; i++) sumidero += tarea.getAsLong();
        double[] v = new double[n];
        for (int i = 0; i < n; i++) {
            long t = System.nanoTime();
            sumidero += tarea.getAsLong();
            v[i] = (System.nanoTime() - t) / 1e6;
        }
        double media = Arrays.stream(v).average().orElse(0);
        double cuadrados = Arrays.stream(v).map(x -> (x - media) * (x - media)).sum();
        Arrays.sort(v);
        return new Resumen(v[0], cuantil(v, 0.25), cuantil(v, 0.5), cuantil(v, 0.75), media,
                n > 1 ? Math.sqrt(cuadrados / (n - 1)) : 0);
    }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 500), reps = Comun.arg(args, 1, 31);
        Instancia p = new Instancia(n, 7);
        Comun.f("Vecino mas proximo, n=%d, %d repeticiones (ms)%n", n, reps);
        Comun.f("calent.   minimo       q1  mediana       q3    media  desv.tip.%n");
        for (int descartar : new int[] { 0, 200 }) {
            Resumen r = medir(() -> Comun.coste(p, Comun.vecinoDesde(p, 0)), descartar, reps);
            Comun.f("%7d %8.4f %8.4f %8.4f %8.4f %8.4f   %8.4f%n", descartar, r.minimo(),
                    r.q1(), r.mediana(), r.q3(), r.media(), r.desviacion());
        }
    }
}
