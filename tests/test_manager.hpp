#include <QObject>

class TestRecipeManager : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void init();

    void testInitialDatabase();  
    void testFindAndFiltering(); 
    void testBubbleSort();       
    void testWeekMenu(); 

    void cleanupTestCase();             
    void cleanup();       

          
};
