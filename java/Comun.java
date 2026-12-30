// Comun.java - Biblioteca comun del proyecto (Modulo 9)
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Locale;

final class Comun {
    static final int INF = 1_000_000_000;        // cabe en int y admite una suma

    private Comun() { }                          // clase de utilidades: sin objetos

    static int[] crearDemandas(int n, int semilla, int minimo, int maximo) {
        Azar g = new Azar(semilla + 1000);
        int[] q = new int[n];
        for (int i = 1; i < n; i++) q[i] = g.entre(minimo, maximo);
        return q;
    }

    static long coste(Instancia p, int[] r) {
        long total = p.dist(r[p.n - 1], r[0]);
        for (int i = 0; i + 1 < p.n; i++) total += p.dist(r[i], r[i + 1]);
        return total;
    }

    static boolean valida(int n, int[] r) {
        if (r.length != n) return false;
        boolean[] visto = new boolean[n];
        for (int v : r) {
            if (v < 0 || v >= n || visto[v]) return false;
            visto[v] = true;
        }
        return true;
    }

    static String texto(int[] r) {
        StringBuilder s = new StringBuilder();
        for (int v : r) s.append(v).append('-');
        return s.append(r[0]).toString();
    }

    /** Vecino mas proximo desde 'inicio'. */
    static int[] vecinoDesde(Instancia p, int inicio) {
        int n = p.n, actual = inicio;
        boolean[] visto = new boolean[n];
        int[] ruta = new int[n];
        visto[inicio] = true;
        ruta[0] = inicio;
        for (int k = 1; k < n; k++) {
            int mejor = -1;
            for (int j = 0; j < n; j++)
                if (!visto[j] && (mejor < 0 || p.dist(actual, j) < p.dist(actual, mejor)))
                    mejor = j;
            visto[mejor] = true;
            ruta[k] = actual = mejor;
        }
        return ruta;
    }

    /** printf con punto decimal en cualquier configuracion regional. */
    static void f(String formato, Object... datos) {
        System.out.print(String.format(Locale.ROOT, formato, datos));
    }

    /** Maximo de memoria residente (KiB) segun /proc; -1 si no esta disponible. */
    static long memoriaPicoKb() {
        try {
            for (String linea : Files.readAllLines(Path.of("/proc/self/status")))
                if (linea.startsWith("VmHWM:"))
                    return Long.parseLong(linea.replaceAll("\\D", ""));
        } catch (IOException e) {
            return -1;
        }
        return -1;
    }

    static int arg(String[] args, int pos, int defecto) {
        return args.length > pos ? Integer.parseInt(args[pos]) : defecto;
    }
}
