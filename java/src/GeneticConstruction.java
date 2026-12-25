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

        if (name == null || name.isEmpty()) {
            System.out.println(
                "Ошибка: имя конструкции не может быть пустым"
            );
        }

        if (gene == null) {
            System.out.println(
                "Ошибка: конструкция не содержит ген"
            );
        }

        System.out.println(
            "Создана генетическая конструкция: " + name
        );
    }

    public final void setSimulationMode(SimulationMode mode) {
        if (mode == null) {
            throw new IllegalArgumentException("Режим симуляции не задан");
        }
        this.mode = mode;
    }

    public boolean checkConstruction() {
        if (name == null || name.isEmpty()) {
            System.out.println(
                "Ошибка: имя конструкции не задано"
            );
            return false;
        }

        if (gene == null) {
            System.out.println(
                "Ошибка: конструкция не содержит ген"
            );
            return false;
        }

        if (!gene.validate()) {
            System.out.println(
                "Ошибка: ген не прошёл проверку"
            );
            return false;
        }

        System.out.println(
            "Проверка конструкции пройдена"
        );

        return true;
    }

    public void simulate() {
        if (!checkConstruction()) {
            System.out.println(
                "Моделирование конструкции не выполнено"
            );
            return;
        }

        System.out.println(mode.render(gene));
        System.out.println(
            "Моделирование конструкции " + name + " выполнено"
        );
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
