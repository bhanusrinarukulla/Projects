import java.util.*;

public class Automated_Food_Ordering_System {

    // Menu items with prices
    static Map<String, Double> menu = new LinkedHashMap<>();

    static {
        menu.put("1. Burger", 80.0);
        menu.put("2. Pizza", 120.0);
        menu.put("3. Sandwich", 60.0);
        menu.put("4. Fries", 50.0);
        menu.put("5. Coke", 40.0);
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        Map<String, Integer> cart = new LinkedHashMap<>();
        double total = 0.0;
        int choice;

        System.out.println("====== Welcome to Automated Food Ordering System ======\n");

        do {
            System.out.println("Menu:");
            for (Map.Entry<String, Double> item : menu.entrySet()) {
                System.out.println(item.getKey() + " - Rs." + item.getValue());
            }

            System.out.print("\nEnter item number to add to cart (0 to checkout): ");
            choice = sc.nextInt();

            if (choice >= 1 && choice <= menu.size()) {
                String itemName = (String) menu.keySet().toArray()[choice - 1];
                System.out.print("Enter quantity: ");
                int qty = sc.nextInt();

                cart.put(itemName, cart.getOrDefault(itemName, 0) + qty);
                System.out.println(qty + " x " + itemName + " added to cart.\n");
            } else if (choice != 0) {
                System.out.println("Invalid choice. Please try again.\n");
            }

        } while (choice != 0);

        System.out.println("\n===== Your Order Summary =====");
        for (Map.Entry<String, Integer> order : cart.entrySet()) {
            double price = menu.get(order.getKey());
            double itemTotal = price * order.getValue();
            total += itemTotal;
            System.out.println(order.getKey() + " x " + order.getValue() + " = Rs." + itemTotal);
        }

        System.out.println("---------------------------------");
        System.out.println("Total Amount: Rs." + total);
        System.out.println("Thank you for ordering! Visit again :)");

        sc.close();
    }
}
