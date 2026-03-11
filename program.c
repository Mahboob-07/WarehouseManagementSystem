#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LOW_STOCK_LIMIT 5
#define DATA_FILE "warehouse.dat"

// Structure for Product
struct Product
{
    int id;
    char name[50];
    int quantity;
    float price;
};

// Function prototypes
int generateProductID();
void addProduct();
void displayProducts();
void searchProduct();
void dispatchProduct();
void updateProduct();
void totalStockValue();
void lowStockAlert();
void deleteProduct();
void exportToTextFile();
void exportDispatchRecords();

// Generate next Product ID
int generateProductID()
{
    struct Product p;
    FILE *fp = fopen(DATA_FILE, "rb");
    int maxID = 0;
    if (!fp)
        return 1;
    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.id > maxID)
            maxID = p.id;
    }
    fclose(fp);
    return maxID + 1;
}

// Add product
void addProduct()
{
    struct Product p;
    FILE *fp = fopen(DATA_FILE, "ab");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("Error opening file!\n");
        return;
    }

    p.id = generateProductID();
    printf("Generated Product ID: %d\n", p.id);

    printf("Enter Product Name: ");
    scanf(" %[^\n]", p.name);

    do
    {
        printf("Enter Quantity: ");
        scanf("%d", &p.quantity);
        if (p.quantity < 0)
            printf("Quantity cannot be negative!\n");
    } while (p.quantity < 0);

    do
    {
        printf("Enter Price: ");
        scanf("%f", &p.price);
        if (p.price < 0)
            printf("Price cannot be negative!\n");
    } while (p.price < 0);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("Product added successfully!\n");
}

// Display products
void displayProducts()
{
    struct Product p;
    FILE *fp = fopen(DATA_FILE, "rb");
    printf("\n============ Warehouse Management System ============\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    printf("\n%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Price", "Value");
    printf("--------------------------------------------------------------\n");
    while (fread(&p, sizeof(p), 1, fp))
    {
        printf("%-5d %-20s %-10d %-10.2f %-10.2f\n",
               p.id, p.name, p.quantity, p.price, p.quantity * p.price);
    }
    fclose(fp);
}

// Search product by ID or Name
void searchProduct()
{
    struct Product p;
    int id, found = 0;
    char searchName[50];
    FILE *fp = fopen(DATA_FILE, "rb");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    int choice;
    printf("Search by: \n 1. ID \n 2. Name \nEnter your choice: ");
    scanf("%d", &choice);
    if (choice == 1)
    {
        printf("Enter Product ID: ");
        scanf("%d", &id);
        while (fread(&p, sizeof(p), 1, fp))
        {
            if (p.id == id)
            {
                printf("\n%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Price", "Value");
                printf("--------------------------------------------------------------\n");
                printf("%-5d %-20s %-10d %-10.2f %-10.2f\n",
                       p.id, p.name, p.quantity, p.price, p.quantity * p.price);
                found = 1;
                break;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter Product Name: ");
        scanf(" %[^\n]", searchName);
        while (fread(&p, sizeof(p), 1, fp))
        {
            if (strcasecmp(p.name, searchName) == 0)
            {
                printf("\n%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Price", "Value");
                printf("--------------------------------------------------------------\n");
                printf("%-5d %-20s %-10d %-10.2f %-10.2f\n",
                       p.id, p.name, p.quantity, p.price, p.quantity * p.price);
                found = 1;
                break;
            }
        }
    }
    else
    {
        printf("Invalid choice!\n");
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

// Dispatch product
void dispatchProduct()
{
    struct Product p;
    int id, qtyDispatch, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb+");
    FILE *dispatchFile = fopen("dispatch_temp.dat", "ab"); // store dispatches temporarily

    printf("\n===== Warehouse Management System =====\n");

    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID to dispatch: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.id == id)
        {
            printf("Current Quantity in Stock: %d\n", p.quantity);
            printf("Enter Quantity to Dispatch: ");
            scanf("%d", &qtyDispatch);

            if (qtyDispatch > p.quantity)
            {
                printf("Error: Not enough stock available!\n");
            }
            else
            {
                p.quantity -= qtyDispatch;
                fseek(fp, -sizeof(p), SEEK_CUR);
                fwrite(&p, sizeof(p), 1, fp);

                // Save dispatch record
                struct Product dispatched = p;
                dispatched.quantity = qtyDispatch; // quantity dispatched
                fwrite(&dispatched, sizeof(dispatched), 1, dispatchFile);

                printf("Dispatch successful! Remaining Stock: %d\n", p.quantity);
            }
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
    fclose(dispatchFile);
}

// Update product details
void updateProduct()
{
    struct Product p;
    int id, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb+");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID to update: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.id == id)
        {
            found = 1;
            printf("Current Name: %s\n", p.name);
            printf("Enter new Name (or press Enter to keep current): ");
            getchar(); // consume leftover newline
            char newName[50];
            fgets(newName, sizeof(newName), stdin);
            if (newName[0] != '\n')
            {
                newName[strcspn(newName, "\n")] = '\0'; // remove newline
                strcpy(p.name, newName);
            }

            printf("Current Quantity: %d\n", p.quantity);
            int newQty;
            printf("Enter new Quantity (-1 to keep current): ");
            scanf("%d", &newQty);
            if (newQty >= 0)
                p.quantity = newQty;

            printf("Current Price: %.2f\n", p.price);
            float newPrice;
            printf("Enter new Price (-1 to keep current): ");
            scanf("%f", &newPrice);
            if (newPrice >= 0)
                p.price = newPrice;

            fseek(fp, -sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);

            printf("Product updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Product not found!\n");

    fclose(fp);
}

// Total stock value
void totalStockValue()
{
    struct Product p;
    float total = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }
    while (fread(&p, sizeof(p), 1, fp))
        total += p.quantity * p.price;
    fclose(fp);
    printf("Total Stock Value: %.2f\n", total);
}

// Low stock alert
void lowStockAlert()
{
    struct Product p;
    FILE *fp = fopen(DATA_FILE, "rb");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    printf("\nLow Stock Products (Quantity < %d):\n", LOW_STOCK_LIMIT);
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");
    printf("----------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.quantity < LOW_STOCK_LIMIT)
        {
            printf("%-5d %-20s %-10d %-10.2f\n", p.id, p.name, p.quantity, p.price);
        }
    }
    fclose(fp);
}

// Delete product
void deleteProduct()
{
    struct Product p;
    int id, found = 0;
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found!\n");
        return;
    }

    printf("Enter Product ID to delete: ");
    scanf("%d", &id);

    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.id == id)
            found = 1;
        else
            fwrite(&p, sizeof(p), 1, temp);
    }
    fclose(fp);
    fclose(temp);

    remove(DATA_FILE);
    rename("temp.dat", DATA_FILE);

    if (found)
        printf("Product deleted successfully!\n");
    else
        printf("Product not found!\n");
}

// Export to text file
void exportToTextFile()
{
    struct Product p;
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *out = fopen("warehouse.txt", "w");
    printf("\n===== Warehouse Management System =====\n");
    if (!fp)
    {
        printf("No products found! Cannot export.\n");
        return;
    }
    if (!out)
    {
        printf("Error creating warehouse.txt!\n");
        fclose(fp);
        return;
    }

    fprintf(out, "%-5s %-20s %-10s %-10s %-10s\n", "ID", "Name", "Quantity", "Price", "Value");
    fprintf(out, "--------------------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp))
    {
        fprintf(out, "%-5d %-20s %-10d %-10.2f %-10.2f\n",
                p.id, p.name, p.quantity, p.price, p.quantity * p.price);
    }

    fclose(fp);
    fclose(out);
    printf("Data exported successfully to warehouse.txt!\n");
}
// Export dispatch records in tabular format
void exportDispatchRecords()
{
    struct Product p;
    FILE *dispatchFile = fopen("dispatch_temp.dat", "rb");
    FILE *outFile = fopen("dispatch_records.txt", "w");
    printf("\n===== Warehouse Management System =====\n");
    if (!dispatchFile)
    {
        printf("No dispatch records found!\n");
        return;
    }
    if (!outFile)
    {
        printf("Error creating dispatch_records.txt!\n");
        fclose(dispatchFile);
        return;
    }

    fprintf(outFile, "%-5s %-20s %-10s\n", "ID", "Name", "Dispatched Quantity");
    fprintf(outFile, "-----------------------------------------\n");

    while (fread(&p, sizeof(p), 1, dispatchFile))
    {
        fprintf(outFile, "%-5d %-20s %-10d\n", p.id, p.name, p.quantity);
    }

    fclose(dispatchFile);
    fclose(outFile);

    printf("Dispatch records exported successfully to dispatch_records.txt!\n");
}

// Main menu
int main()
{
    int choice;
    while (1)
    {
        printf("\n===== Warehouse Management System =====\n");
        printf("1. Add Product\n2. Display Products\n3. Search Product\n4. Dispatch Products\n");
        printf("5. Update Product\n6. Total Stock Value\n7. Low Stock Alert\n8. Delete Product\n");
        printf("9. Export to Text File\n10. Export Dispatch Records\n11. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (choice)
        {
        case 1:
            addProduct();
            break;
        case 2:
            displayProducts();
            break;
        case 3:
            searchProduct();
            break;
        case 4:
            dispatchProduct();
            break;
        case 5:
            updateProduct();
            break;
        case 6:
            totalStockValue();
            break;
        case 7:
            lowStockAlert();
            break;
        case 8:
            deleteProduct();
            break;
        case 9:
            exportToTextFile();
            break;
        case 10:
            exportDispatchRecords();
            break;
        case 11:
            exit(0);
        default:
            printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
