// Azar.java - Generador reproducible, equivalente a std::minstd_rand

/** Generador congruencial MINSTD: x <- 48271 x mod (2^31 - 1). */
final class Azar {
    private long estado;                         // long: el producto supera 2^31

    Azar(int semilla) { estado = semilla; }

    int siguiente() {
        estado = estado * 48271L % 2147483647L;
        return (int) estado;
    }

    int entre(int a, int b) { return a + siguiente() % (b - a + 1); }
}
