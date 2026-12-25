// Неизменяемое значение длины условной последовательности.
public final class SequenceLength implements Comparable<SequenceLength> {
    private final long count;

    public SequenceLength(long count) {
        if (count < 0) {
            throw new GeneticRuleException("Длина не может быть отрицательной");
        }

        this.count = count;
    }

    public SequenceLength plus(SequenceLength other) {
        if (other.count > Long.MAX_VALUE - count) {
            throw new GeneticRuleException("Суммарная длина слишком велика");
        }

        return new SequenceLength(count + other.count);
    }

    // Доступ в пределах пакета для форматирования.
    long count() {
        return count;
    }

    @Override
    public int compareTo(SequenceLength other) {
        return Long.compare(count, other.count);
    }

    @Override
    public boolean equals(Object object) {
        return object instanceof SequenceLength other && count == other.count;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(count);
    }

    @Override
    public String toString() {
        return SequenceLengthFormatter.format(this);
    }
}
