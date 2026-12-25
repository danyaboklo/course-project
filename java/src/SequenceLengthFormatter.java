// Класс и метод доступны только внутри пакета.
final class SequenceLengthFormatter {
    private SequenceLengthFormatter() {
    }

    static String format(SequenceLength length) {
        return length.count() + " симв.";
    }
}
