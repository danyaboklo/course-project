public class GeneticConstruction {
    private final String name;
    private final Gene gene;
    private SimulationMode mode;

    public GeneticConstruction(String name, Gene gene) {
        this(name, gene, new SummarySimulation());
    }

    public GeneticConstruction(String name, Gene gene, SimulationMode mode) {
        this.name = name;
        this.gene = gene;
        setSimulationMode(mode);

        requireValidGene();
        System.out.println("Создана генетическая конструкция: " + name);
    }

    public final void setSimulationMode(SimulationMode mode) {
        if (mode == null) {
            throw new InvalidConstructionException("Режим симуляции не задан");
        }
        this.mode = mode;
    }

    private Gene requireValidGene() {
        if (name == null || name.isEmpty()) {
            throw new InvalidConstructionException("Имя конструкции не задано");
        }
        if (gene == null) {
            throw new InvalidConstructionException("Конструкция не содержит доступный ген");
        }
        if (!gene.validate()) {
            throw new InvalidConstructionException("Ген не прошёл проверку");
        }
        return gene;
    }

    public boolean checkConstruction() {
        requireValidGene();
        System.out.println("Проверка конструкции пройдена");
        return true;
    }

    public void simulate() {
        Gene validGene = requireValidGene();
        System.out.println("Проверка конструкции пройдена");
        System.out.println(mode.render(validGene));
        System.out.println("Моделирование конструкции " + name + " выполнено");
    }

    public void printInfo() {
        System.out.println(toString());

        if (gene != null) {
            gene.printInfo();
        } else {
            System.out.println(
                "Связанный ген не существует"
            );
        }
    }

    public void reportComponent(BaseDnaComponent component) {
        System.out.println("Конструкция " + name + " получила компонент:\n" + component.describe());
    }

    @Override
    public String toString() {
        return "Конструкция: " + name;
    }
}
