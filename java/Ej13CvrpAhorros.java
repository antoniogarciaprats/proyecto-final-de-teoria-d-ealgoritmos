// Ejemplo 13. Reparto con capacidad: algoritmo de los ahorros (voraz)
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

public class Ej13CvrpAhorros {
    record Par(int ahorro, int i, int j) { }

    public static void main(String[] args) {
        int n = Comun.arg(args, 0, 11), semilla = Comun.arg(args, 1, 5);
        int Q = Comun.arg(args, 2, 20);
        Instancia p = new Instancia(n, semilla);
        int[] carga = Comun.crearDemandas(n, semilla, 1, 9);
        long t = System.nanoTime();

        List<Par> pares = new ArrayList<>();
        for (int i = 1; i < n; i++)
            for (int j = i + 1; j < n; j++)
                pares.add(new Par(p.dist(0, i) + p.dist(0, j) - p.dist(i, j), i, j));
        pares.sort(Comparator.comparingInt(Par::ahorro).reversed()
                .thenComparingInt(Par::i).thenComparingInt(Par::j));

        // Cada cliente empieza solo. rutas.get(r) guarda la secuencia de la ruta r
        List<List<Integer>> rutas = new ArrayList<>();
        int[] rutaDe = new int[n];
        for (int i = 0; i < n; i++) {
            rutas.add(new ArrayList<>(i == 0 ? List.of() : List.of(i)));
            rutaDe[i] = i;
        }
        int fusiones = 0;
        for (Par x : pares) {
            if (x.ahorro() <= 0) break;
            int a = rutaDe[x.i()], b = rutaDe[x.j()];
            if (a == b || carga[a] + carga[b] > Q) continue;
            List<Integer> A = rutas.get(a), B = rutas.get(b);
            boolean iFin = A.get(A.size() - 1) == x.i(), jIni = B.get(0) == x.j();
            boolean iExtremo = iFin || A.get(0) == x.i();
            boolean jExtremo = jIni || B.get(B.size() - 1) == x.j();
            if (!iExtremo || !jExtremo) continue;            // punto interior
            if (!iFin) Collections.reverse(A);               // i al final de A
            if (!jIni) Collections.reverse(B);               // j al principio de B
            for (int c : B) rutaDe[c] = a;
            A.addAll(B);
            B.clear();
            carga[a] += carga[b];
            fusiones++;
        }

        int total = 0, camion = 1;
        for (int r = 1; r < n; r++) {
            List<Integer> A = rutas.get(r);
            if (A.isEmpty()) continue;
            StringBuilder s = new StringBuilder("0");
            int d = 0, previo = 0;
            for (int c : A) {
                d += p.dist(previo, c);
                previo = c;
                s.append('-').append(c);
            }
            d += p.dist(previo, 0);
            total += d;
            Comun.f("Camion %d: carga %2d, distancia %4d, ruta %s-0%n", camion++, carga[r],
                    d, s);
        }
        Comun.f("Fusiones: %d  coste total: %d%n", fusiones, total);
        Comun.f("Tiempo: %.3f ms%n", (System.nanoTime() - t) / 1e6);
    }
}
