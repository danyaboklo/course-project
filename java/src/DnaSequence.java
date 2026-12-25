public class DnaSequence {
    private String sequence;

    public DnaSequence(String sequence) {
        if (!isValidSequence(sequence)) {
            throw new InvalidSequenceException("Некорректная последовательность ДНК");
        }
        this.sequence = sequence;
        System.out.println("Создана последовательность ДНК");
    }

    // Конструктор копирования
    public DnaSequence(DnaSequence source) {
        this(requireSequence(source));
    }

    private static String requireSequence(DnaSequence source) {
        if (source == null) {
            throw new IllegalArgumentException(
                "Источник копирования не может быть null"
            );
        }

        return source.sequence;
    }

    public String getSequence() {
        return sequence;
    }

    // Контролируемое изменение последовательности
    public void setSequence(String sequence) {
        if (!isValidSequence(sequence)) {
            throw new InvalidSequenceException("Некорректная последовательность ДНК");
        }

        this.sequence = sequence;
    }

    public boolean validate() {
        return isValidSequence(sequence);
    }

    static boolean isValidSequence(String sequence) {
        if (sequence == null || sequence.isEmpty()) {
            return false;
        }

        for (int i = 0; i < sequence.length(); i++) {
            char nucleotide = sequence.charAt(i);

            if (nucleotide != 'A' &&
                nucleotide != 'T' &&
                nucleotide != 'G' &&
                nucleotide != 'C') {
                return false;
            }
        }

        return true;
    }

    public boolean containsMotif(char nucleotide) {
        return sequence.indexOf(nucleotide) >= 0;
    }

    public boolean containsMotif(String motif) {
        if (motif == null || motif.isEmpty()) {
            return false;
        }

        return sequence.contains(motif);
    }

    public void printSequence() {
        System.out.println(toString());
    }

    @Override
    public String toString() {
        return "Последовательность ДНК: " + sequence;
    }
}
