import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.Optional;
import java.util.TreeMap;

public final class ComponentRegistry {
    public record LengthExtrema(ComponentSummary minimum, ComponentSummary maximum) {
    }

    private final int minLength;
    private final List<BaseDnaComponent> components = new ArrayList<>();

    public ComponentRegistry(int minLength) {
        if (minLength < 0) {
            throw new GeneticRuleException("Длина не может быть отрицательной");
        }
        this.minLength = minLength;
    }

    public void add(BaseDnaComponent component) {
        if (component == null || !component.validate()) {
            throw new GeneticRuleException("Некорректный компонент реестра");
        }
        components.add(component);
    }

    public int size() {
        return components.size();
    }

    public void sortByName() {
        components.sort((left, right) -> left.getName().compareTo(right.getName()));
    }

    public Optional<ComponentSummary> find(String name) {
        return components.stream()
            .filter(component -> component.getName().equals(name))
            .findFirst()
            .map(ComponentRegistry::summarize);
    }

    public List<ComponentSummary> snapshot() {
        return components.stream().map(ComponentRegistry::summarize).toList();
    }

    public TreeMap<String, Integer> countByType() {
        TreeMap<String, Integer> counts = new TreeMap<>();
        components.forEach(component -> counts.merge(component.getComponentType(), 1, Integer::sum));
        return counts;
    }

    public Optional<LengthExtrema> extrema() {
        List<ComponentSummary> summaries = snapshot();
        Comparator<ComponentSummary> byLength = Comparator.comparingInt(ComponentSummary::length);

        return summaries.stream().min(byLength).map(minimum ->
            new LengthExtrema(minimum, summaries.stream().max(byLength).orElseThrow()));
    }

    public int countAtLeastLimit() {
        return Math.toIntExact(components.stream()
            .filter(component -> lengthOf(component) >= this.minLength).count());
    }

    public boolean hasAtLeastLimit() {
        return components.stream().anyMatch(component -> lengthOf(component) >= minLength);
    }

    public List<ComponentSummary> copyAtLeastLimit() {
        return snapshot().stream().filter(summary -> summary.length() >= minLength).toList();
    }

    public List<String> namesAtLeastLimit() {
        return components.stream()
            .filter(component -> lengthOf(component) >= minLength)
            .map(BaseDnaComponent::getName)
            .toList();
    }

    public int removeBelowLimit() {
        int previousSize = components.size();
        components.removeIf(component -> lengthOf(component) < minLength);
        return previousSize - components.size();
    }

    public static long sumCounts(List<Integer> values) {
        return values.stream().mapToLong(Integer::longValue).sum();
    }

    private static int lengthOf(BaseDnaComponent component) {
        return component.getDnaSequenceText().length();
    }

    private static ComponentSummary summarize(BaseDnaComponent component) {
        return new ComponentSummary(component.getName(), component.getComponentType(), lengthOf(component));
    }
}
