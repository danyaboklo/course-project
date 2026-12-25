public final class SummarySimulation implements SimulationMode {
    @Override
    public String render(Gene gene) {
        return "Краткий режим: " + gene.getName();
    }
}
