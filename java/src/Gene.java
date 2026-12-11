
public class Gene
{
    private final String name;
    private final DnaSequence dnaSequence;
    private boolean expressionActive;

    public Gene()
    {
        this("ArrayGene", "ATGC");
    }

    public Gene(String name, String sequence)
    {
        this.name = name;
        this.dnaSequence = new DnaSequence(sequence);
        this.expressionActive = false;

        if (!validate())
        {
            System.out.println("Ошибка: некорректный ген");
        }
        else
        {
            System.out.println("Создан ген: " + name);
        }
    }

    public boolean validate()
    {
        return name != null &&
               !name.isEmpty() &&
               dnaSequence.validate();
    }

    public void activateExpression()
    {
        if (!validate())
        {
            System.out.println(
                "Ошибка: экспрессия некорректного гена невозможна"
            );
            return;
        }

        expressionActive = true;

        System.out.println(
            "Экспрессия гена " + name + " активирована"
        );
    }

    public void deactivateExpression()
    {
        expressionActive = false;

        System.out.println(
            "Экспрессия гена " + name + " деактивирована"
        );
    }

    public void printInfo()
    {
        System.out.println(toString());
    }

    @Override
    public String toString()
    {
        return "Ген: " + name + "\n" +
               "Экспрессия: " +
               (expressionActive ? "активна" : "неактивна") +
               "\n" +
               dnaSequence.toString();
    }
}
