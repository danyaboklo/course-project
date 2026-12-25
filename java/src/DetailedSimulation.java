public final class DetailedSimulation implements SimulationMode {
    @Override
    public String render(Gene gene) {
        return "Подробный режим: " + gene.getName() +
            ", длина строки: " + gene.getDnaSequenceText().length() +
            ", активность: " + (gene.isExpressionActive() ? "да" : "нет");
    }
}
