
import java.lang.ref.WeakReference;

public class GeneticConstruction
{
    private final String name;
    private final WeakReference<Gene> gene;

    public GeneticConstruction(String name, Gene gene)
    {
        this.name = name;
        this.gene = new WeakReference<>(gene);

        if (name == null || name.isEmpty())
        {
            System.out.println(
                "Ошибка: имя конструкции не может быть пустым"
            );
        }

        if (gene == null)
        {
            System.out.println(
                "Ошибка: конструкция не содержит ген"
            );
        }

        System.out.println(
            "Создана генетическая конструкция: " + name
        );
    }

    public boolean checkConstruction()
    {
        if (name == null || name.isEmpty())
        {
            System.out.println(
                "Ошибка: имя конструкции не задано"
            );
            return false;
        }

        Gene availableGene = gene.get();

        if (availableGene == null)
        {
            System.out.println(
                "Ошибка: конструкция не содержит доступный ген"
            );
            return false;
        }

        if (!availableGene.validate())
        {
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

    public void simulate()
    {
        if (!checkConstruction())
        {
            System.out.println(
                "Моделирование конструкции не выполнено"
            );
            return;
        }

        System.out.println(
            "Моделирование конструкции " + name + " выполнено"
        );
    }

    public void printInfo()
    {
        System.out.println(toString());

        Gene availableGene = gene.get();

        if (availableGene != null)
        {
            availableGene.printInfo();
        }
        else
        {
            System.out.println(
                "Связанный ген больше не существует"
            );
        }
    }

    @Override
    public String toString()
    {
        return "Конструкция: " + name;
    }
}
