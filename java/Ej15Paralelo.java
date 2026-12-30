// Ejemplo 15. Fuerza bruta en paralelo: una tarea por cada primer cliente
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.concurrent.Callable;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;

public class Ej15Paralelo {
    /** Permuta v[nivel..n-1] arrastrando el coste; devuelve el minimo. Sin poda. */
    static int permutar(Instancia p, int[] v, int nivel, int coste) {
        if (nivel == p.n) return coste + p.dist(v[p.n - 1], 0);
        int mejor = Comun.INF;
        for (int k = nivel; k < p.n; k++) {
            int t = v[nivel]; v[nivel] = v[k]; v[k] = t;
            mejor = Math.min(mejor,
                    permutar(p, v, nivel + 1, coste + p.dist(v[nivel - 1], v[nivel])));
            t = v[nivel]; v[nivel] = v[k]; v[k] = t;
        }
        return mejor;
    }

    static int tarea(Instancia p, int primero) {
        int[] v = new int[p.n];                    // cada tarea trabaja en su copia
        Arrays.setAll(v, i -> i);
        v[1] = primero;
        v[primero] = 1;
        return permutar(p, v, 2, p.dist(0, primero));
    }

    public static void main(String[] args)
            throws InterruptedException, ExecutionException {
        Instancia p = new Instancia(Comun.arg(args, 0, 12), Comun.arg(args, 1, 7));
        List<Callable<Integer>> tareas = new ArrayList<>();
        for (int j = 1; j < p.n; j++) {
            final int primero = j;
            tareas.add(() -> tarea(p, primero));
        }
        for (Callable<Integer> c : tareas.subList(0, 2))          // calentamiento
            try { c.call(); } catch (Exception e) { throw new IllegalStateException(e); }
        double base = 0;
        for (int hilos = 1; hilos <= 4; hilos *= 2) {
            ExecutorService equipo = Executors.newFixedThreadPool(hilos);
            long t = System.nanoTime();
            int mejor = Comun.INF;
            for (Future<Integer> f : equipo.invokeAll(tareas))    // espera a todas
                mejor = Math.min(mejor, f.get());
            double ms = (System.nanoTime() - t) / 1e6;
            equipo.shutdown();
            if (hilos == 1) base = ms;
            Comun.f("Trabajadores %d: coste %d, %9.1f ms, aceleracion %.2f%n", hilos, mejor,
                    ms, base / ms);
        }
    }
}
