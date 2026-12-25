public final class ModelStatistics {
    private ModelStatistics() {
    }

    public static <T extends Number> double percentage(T part, T whole) {
        if (part == null || whole == null) {
            throw new GeneticRuleException("Числовой показатель не задан");
        }

        double numerator = part.doubleValue();
        double denominator = whole.doubleValue();

        if (!Double.isFinite(numerator) || !Double.isFinite(denominator) ||
            denominator <= 0 || numerator < 0 || numerator > denominator) {
            throw new GeneticRuleException("Некорректное отношение части к целому");
        }

        return 100.0 * (numerator / denominator);
    }
}
