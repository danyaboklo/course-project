// Фиксированный набор вариантов результата условного анализа.
public sealed interface AnalysisResult permits AnalysisResult.Length, AnalysisResult.Count, AnalysisResult.Notice {
    record Length(long symbols) implements AnalysisResult {
    }

    record Count(int components) implements AnalysisResult {
    }

    record Notice(String message) implements AnalysisResult {
    }

    static String describe(AnalysisResult result) {
        return switch (result) {
            case Length length -> "Длина строк: " + length.symbols() + " симв.";
            case Count count -> "Компонентов: " + count.components();
            case Notice notice -> "Сообщение: " + notice.message();
        };
    }
}
