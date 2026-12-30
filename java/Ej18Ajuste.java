// Ejemplo 18. Que cota explica las medidas? Ajuste de modelos t = c f(n)
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import java.util.function.DoubleUnaryOperator;
import java.util.stream.IntStream;

public class Ej18Ajuste {
    record Modelo(String nombre, DoubleUnaryOperator ln) { }

    static double lnFactorial(double n) {                // Java no incluye lgamma
        return IntStream.rangeClosed(2, (int) n).mapToDouble(Math::log).sum();
    }

    public static void main(String[] args) throws IOException {
        final double LN2 = Math.log(2);
        List<Modelo> modelos = List.of(                  // ln f(n): sin desbordamiento
            new Modelo("n",       n -> Math.log(n)),
            new Modelo("n log n", n -> Math.log(n) + Math.log(Math.log(n))),
            new Modelo("n^2",     n -> 2 * Math.log(n)),
            new Modelo("n^3",     n -> 3 * Math.log(n)),
            new Modelo("2^n",     n -> n * LN2),
            new Modelo("n^2 2^n", n -> 2 * Math.log(n) + n * LN2),
            new Modelo("n!",      Ej18Ajuste::lnFactorial));
        Path fichero = Path.of(args.length > 0 ? args[0] : "../datos/ajuste_pd_c.csv");
        double[][] datos = Files.readAllLines(fichero).stream()
                .filter(l -> !l.isBlank() && Character.isDigit(l.charAt(0)))   // cabecera
                .map(l -> l.split(","))
                .map(c -> new double[] { Double.parseDouble(c[0]), Double.parseDouble(c[1]) })
                .toArray(double[][]::new);
        int m = datos.length;
        if (m < 3) throw new IllegalArgumentException("Faltan datos en " + fichero);

        // Pendiente log-log por minimos cuadrados: exponente aparente
        double sx = 0, sy = 0, sxx = 0, sxy = 0;
        for (double[] d : datos) {
            double x = Math.log(d[0]), y = Math.log(d[1]);
            sx += x; sy += y; sxx += x * x; sxy += x * y;
        }
        Comun.f("Medidas: %d  (n de %.0f a %.0f)%n", m, datos[0][0], datos[m - 1][0]);
        Comun.f("Exponente aparente log-log: %.2f%n",
                (m * sxy - sx * sy) / (m * sxx - sx * sx));

        String mejor = "";
        double menor = Double.MAX_VALUE;
        System.out.println("modelo      constante c   dispersion");
        for (Modelo mo : modelos) {
            double media = 0, var = 0;
            for (double[] d : datos)
                media += (Math.log(d[1]) - mo.ln().applyAsDouble(d[0])) / m;
            for (double[] d : datos) {
                double r = Math.log(d[1]) - mo.ln().applyAsDouble(d[0]) - media;
                var += r * r / (m - 1);
            }
            Comun.f("%-9s   %11.3e   %10.3f%n", mo.nombre(), Math.exp(media), Math.sqrt(var));
            if (Math.sqrt(var) < menor) { menor = Math.sqrt(var); mejor = mo.nombre(); }
        }
        System.out.println("Modelo mas compatible: " + mejor);
    }
}
