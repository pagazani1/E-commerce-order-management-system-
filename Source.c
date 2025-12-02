#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//------------------------------ Structure Definition ----------------------------

struct user {
    char username[100];
    char password[50];
    char mobile[15];
};

struct product {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct cartItem {
    int productId;
    int quantity;
};

struct order {
    int orderId;
    char username[100];
    int productId;
    int quantity;
    float totalPrice;
};

//------------------------------ Global Variables ----------------------------

struct cartItem cart[100];
int cartCount = 0;

//------------------------------ Function Declarations ----------------------------

void registration();
void login();
void addDefaultProducts();
void addProduct();
void editProduct();
void deleteProduct();
void storePastOrder();
void updateInventoryFile();
void addToCart();
void viewCart();
void placeOrder();
void generateBill();
void searchProduct();


//==============================================================================
//                                   MAIN
//==============================================================================

int main()
{
   

    while (1) {
        int choice;

        printf("\n----- MAIN MENU -----\n");
        printf("1. Registration\n");
        printf("2. Login\n");
        printf("3. Browse Products\n");
        printf("4. Add Items to Cart\n");
        printf("5. View Cart\n");
        printf("6. Place Order\n");
        printf("7. Generate Bill\n");
        printf("8. Add Product\n");
        printf("9. Edit Product\n");
        printf("10. Delete Product\n");
        printf("11. Display Past Order\n");
        printf("12. Update Inventory File\n");
        printf("13. Search Product\n");
        printf("14. EXIT\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: registration(); break;
            case 2: login(); break;
            case 3: addDefaultProducts(); break;
            case 4: addToCart(); break;
            case 5: viewCart(); break;
            case 6: placeOrder(); break;
            case 7: generateBill(); break;
            case 8: addProduct(); break;
            case 9: editProduct(); break;
            case 10: deleteProduct(); break;
            case 11: storePastOrder(); break;
            case 12: updateInventoryFile(); break;
            case 13: searchProduct(); break;
            case 14: exit(0);

            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

//==============================================================================
//                          ADD DEFAULT 20 PRODUCTS
//==============================================================================

void addDefaultProducts() {

    // Always overwrite file and load new items
    FILE *fp = fopen("products.dat", "wb");
    if (!fp) {
        printf("Error opening products.dat!\n");
        return;
    }

    struct product items[20] = {
        {101, "Milk 1L", 52.0, 100},
        {102, "Bread", 35.0, 80},
        {103, "Eggs Pack(12)", 65.0, 90},
        {104, "Rice 1kg", 70.0, 120},
        {105, "Wheat Flour 1kg", 58.0, 110},
        {106, "Sugar 1kg", 45.0, 100},
        {107, "Oil 1L", 130.0, 70},
        {108, "Salt 1kg", 20.0, 200},
        {109, "Tea Powder 250g", 95.0, 50},
        {110, "Coffee Powder 200g", 150.0, 40},
        {111, "Soap", 28.0, 150},
        {112, "Shampoo 100ml", 55.0, 100},
        {113, "Detergent 1kg", 75.0, 90},
        {114, "Toothpaste", 45.0, 100},
        {115, "Paneer 200g", 85.0, 60},
        {116, "Butter 100g", 52.0, 70},
        {117, "Curd 500g", 30.0, 80},
        {118, "Biscuit Pack", 25.0, 140},
        {119, "Chips Pack", 20.0, 160},
        {120, "Soft Drink 500ml", 40.0, 100}
    };

    fwrite(items, sizeof(struct product), 20, fp);
    fclose(fp);

    printf("\nDefault 20 products loaded successfully!\n");
}

//==============================================================================
//                                SEARCH PRODUCT
//==============================================================================

void searchProduct()
{
    int id;
    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

    FILE *fp = fopen("products.dat", "rb");
    if (fp == NULL) {
        printf("\nNo product file found!\n");
        return;
    }

    struct product p;
    int found = 0;

    while (fread(&p, sizeof(struct product), 1, fp)) {
        if (p.id == id) {
            found = 1;
            printf("\n----- PRODUCT FOUND -----\n");
            printf("Product ID : %d\n", p.id);
            printf("Name       : %s\n", p.name);
            printf("Price      : %.2f\n", p.price);
            printf("Quantity   : %d\n", p.quantity);
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nProduct not found!\n");
}

//==============================================================================
//                               REGISTRATION
//==============================================================================

void registration()
{
    struct user user_data;

    getchar();
    printf("\nEnter Username: ");
    scanf(" %[^\n]", user_data.username);

    printf("\nEnter Password: ");
    scanf("%s", user_data.password);

    printf("\nEnter Mobile Number: ");
    scanf("%s", user_data.mobile);

    FILE *fp = fopen("users.dat", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fwrite(&user_data, sizeof(struct user), 1, fp);
    fclose(fp);

    printf("\nRegistration Successful!\n");
}

//==============================================================================
//                               LOGIN
//==============================================================================

void login()
{
    char u[100], p[50];

    getchar();
    printf("\nEnter Username: ");
    scanf(" %[^\n]", u);

    printf("Enter Password: ");
    scanf("%s", p);

    FILE *fp = fopen("users.dat", "r");
    if (fp == NULL) {
        printf("No registered users!\n");
        return;
    }

    struct user temp;
    int found = 0;

    while (fread(&temp, sizeof(struct user), 1, fp)) {
        if (strcmp(temp.username, u) == 0 &&
            strcmp(temp.password, p) == 0) {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("\nLogin Successful!\n");
    else
        printf("\nInvalid username or password!\n");
}

//==============================================================================
//                          BROWSE PRODUCTS
//==============================================================================

// //void browseProducts()
// //{
//   //  FILE *fp = fopen("products.dat", "r");

//     //if (fp == NULL) {
//         printf("\nNo products available!\n");
//         return;
//     }

//     struct product p;

//     printf("\n----- AVAILABLE PRODUCTS -----\n");

//     while (fread(&p, sizeof(struct product), 1, fp)) {
//         printf("\nID: %d", p.id);
//         printf("\nName: %s", p.name);
//         printf("\nPrice: %.2f", p.price);
//         printf("\nQuantity: %d\n", p.quantity);
//     }

//     fclose(fp);
// }

//==============================================================================
//                          ADD TO CART
//==============================================================================

void addToCart()
{
    int id, qty;

    printf("\nEnter Product ID: ");
    scanf("%d", &id);

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    cart[cartCount].productId = id;
    cart[cartCount].quantity = qty;
    cartCount++;

    printf("\nItem Added to Cart!\n");
}

//==============================================================================
//                           VIEW CART
//==============================================================================

void viewCart()
{
    if (cartCount == 0) {
        printf("\nCart Empty!\n");
        return;
    }

    printf("\n----- CART ITEMS -----\n");

    for (int i = 0; i < cartCount; i++) {
        printf("Product ID: %d | Quantity: %d\n",
               cart[i].productId, cart[i].quantity);
    }
}

//==============================================================================
//                             PLACE ORDER
//==============================================================================

void placeOrder()
{
    if (cartCount == 0) {
        printf("\nCart is empty!\n");
        return;
    }

    struct order o;
    int orderID = rand() % 9000 + 1000;
    char username[100];

    getchar();
    printf("\nEnter Username: ");
    scanf(" %[^\n]", username);

    FILE *fp = fopen("orders.dat", "a");

    float grandTotal = 0;

    for (int i = 0; i < cartCount; i++) {
        FILE *fp2 = fopen("products.dat", "r");

        struct product p;
        float price = 0;

        while (fread(&p, sizeof(struct product), 1, fp2)) {
            if (p.id == cart[i].productId) {
                price = p.price;
                break;
            }
        }

        fclose(fp2);

        o.orderId = orderID;
        strcpy(o.username, username);
        o.productId = cart[i].productId;
        o.quantity = cart[i].quantity;
        o.totalPrice = price * o.quantity;

        fwrite(&o, sizeof(struct order), 1, fp);

        grandTotal += o.totalPrice;
    }

    fclose(fp);

    cartCount = 0;

    printf("\nOrder Placed Successfully!");
    printf("\nOrder ID : %d\n", orderID);
    printf("Total Amount : %.2f\n", grandTotal);
}

//==============================================================================
//                           GENERATE BILL
//==============================================================================

void generateBill()
{
    int id;
    printf("\nEnter Order ID: ");
    scanf("%d", &id);

    FILE *fp = fopen("orders.dat", "r");
    FILE *bill = fopen("bill.txt", "a");

    if (!fp) {
        printf("\nNo past orders!\n");
        return;
    }

    struct order o;
    int found = 0;
    float total = 0;

    printf("\n----- BILL -----\n");

    while (fread(&o, sizeof(struct order), 1, fp)) {
        if (o.orderId == id) {
            found = 1;

            printf("Product %d | Qty %d | Price %.2f\n",
                   o.productId, o.quantity, o.totalPrice);

            fprintf(bill, "Order %d | %d | Qty %d | %.2f\n",
                    o.orderId, o.productId, o.quantity, o.totalPrice);

            total += o.totalPrice;
        }
    }

    fclose(fp);
    fclose(bill);

    if (!found) {
        printf("\nInvalid Order ID!\n");
        return;
    }

    printf("\nTotal Bill: %.2f\n", total);
}

//==============================================================================
//                             ADD PRODUCT
//==============================================================================

void addProduct()
{
    struct product p;

    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);

    getchar();
    printf("Enter Name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    FILE *fp = fopen("products.dat", "a");
    fwrite(&p, sizeof(struct product), 1, fp);
    fclose(fp);

    printf("\nProduct Added!\n");
}

//==============================================================================
//                             EDIT PRODUCT
//==============================================================================

void editProduct()
{
    int id, found = 0;
    printf("\nEnter Product ID to edit: ");
    scanf("%d", &id);

    FILE *fp = fopen("products.dat", "r+");

    struct product p;

    while (fread(&p, sizeof(struct product), 1, fp)) {
        if (p.id == id) {
            found = 1;

            getchar();
            printf("New Name: ");
            scanf(" %[^\n]", p.name);

            printf("New Price: ");
            scanf("%f", &p.price);

            printf("New Quantity: ");
            scanf("%d", &p.quantity);

            fseek(fp, -sizeof(struct product), SEEK_CUR);
            fwrite(&p, sizeof(struct product), 1, fp);

            printf("\nProduct Updated!\n");
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nProduct not found!\n");
}

//==============================================================================
//                            DELETE PRODUCT
//==============================================================================

void deleteProduct()
{
    int id, found = 0;

    printf("\nEnter Product ID to delete: ");
    scanf("%d", &id);

    FILE *fp = fopen("products.dat", "r");
    FILE *temp = fopen("temp.dat", "w");

    struct product p;

    while (fread(&p, sizeof(struct product), 1, fp)) {
        if (p.id == id) found = 1;
        else fwrite(&p, sizeof(struct product), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("products.dat");
    rename("temp.dat", "products.dat");

    if (found)
        printf("\nProduct Deleted!\n");
    else
        printf("\nProduct not found!\n");
}

//==============================================================================
//                          CASE 11: DISPLAY PAST ORDERS
//==============================================================================

void storePastOrder()    // name same so case 11 works
{
    FILE *fp = fopen("orders.dat", "r");

    if (fp == NULL) {
        printf("\nNo past orders found!\n");
        return;
    }

    struct order o;
    int count = 0;

    printf("\n========== PAST ORDERS ==========\n");

    // Read each order from file and display it
    while (fread(&o, sizeof(struct order), 1, fp)) {
        count++;

        printf("\nOrder No : %d", count);
        printf("\nOrder ID : %d", o.orderId);
        printf("\nUsername : %s", o.username);
        printf("\nProduct ID : %d", o.productId);
        printf("\nQuantity : %d", o.quantity);
        printf("\nTotal Price : %.2f\n", o.totalPrice);
        printf("--------------------------------------\n");
    }

    fclose(fp);

    if (count == 0)
        printf("\nNo past orders to display!\n");
}

//==============================================================================
//                          UPDATE INVENTORY FILE
//==============================================================================

void updateInventoryFile()
{
    FILE *fp = fopen("products.dat", "r");
    FILE *temp = fopen("updated_products.dat", "w");

    struct product p;

    while (fread(&p, sizeof(struct product), 1, fp)) {
        fwrite(&p, sizeof(struct product), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("products.dat");
    rename("updated_products.dat", "products.dat");

    printf("\nInventory Updated!\n");
}
