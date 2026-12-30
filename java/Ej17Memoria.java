// Ejemplo 17. Memoria prevista y memoria medida para la tabla de Held-Karp
import java.util.Arrays;

public class Ej17Memoria {
    public static void main(String[] args) {
        int maximo = Comun.arg(args, 0, 22);
        Runtime jvm = Runtime.getRuntime();
        long base = Comun.memoriaPicoKb();
        System.out.println("Memoria residente inicial: " + base + " KiB");
        System.out.println(" n   prevista (KiB)   medida (KiB)   medida/prevista"
                + "   monticulo (KiB)");
        for (int n = 14; n <= maximo; n += 2) {
            int celdas = Math.multiplyExact(n - 1, 1 << (n - 1));
            double prevista = celdas * (double) Integer.BYTES / 1024;
            int[] T = new int[celdas];
            Arrays.setAll(T, k -> k);
            long medida = Comun.memoriaPicoKb() - base;
            long monticulo = (jvm.totalMemory() - jvm.freeMemory()) / 1024;
            Comun.f("%2d   %14.0f   %12d   %15.2f   %15d%n", n, prevista, medida,
                    medida / prevista, monticulo);
            if (T[celdas - 1] != celdas - 1) return;
        }
    }
}
