import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public final class ComponentCatalog<T extends Activatable> {
    private final List<T> items = new ArrayList<>();

    public void add(T item) {
        if (item == null) {
            throw new GeneticRuleException("Компонент не задан");
        }

        items.add(item);
    }

    public T get(int index) {
        return items.get(index);
    }

    public int size() {
        return items.size();
    }

    public int countActive() {
        int count = 0;
        for (T item : items) {
            if (item.isActive()) {
                count++;
            }
        }
        return count;
    }

    // U — параметр метода, отличный от параметра класса T.
    public <U extends T> void takeAll(ComponentCatalog<U> other) {
        Objects.requireNonNull(other);

        if (this == other) {
            return;
        }

        items.addAll(other.items);
        other.items.clear();
    }
}
