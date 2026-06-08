#ifndef PHEROMONEMATRIX_H
#define PHEROMONEMATRIX_H

class PheromoneMatrix {
private:
    double** positive;
    double** negative;
    int size;
public:
    PheromoneMatrix(int n, double initPositive, double initNegative);
    ~PheromoneMatrix();

    int getSize() const;
    double getPositive(int i, int j) const;
    double getNegative(int i, int j) const;
    double getEffective(int i, int j) const;

    void setPositive(int i, int j, double val);
    void setNegative(int i, int j, double val);
    void addPositive(int i, int j, double val);
    void addNegative(int i, int j, double val);
    void setSymmetricPositive(int i, int j, double val);
    void setSymmetricNegative(int i, int j, double val);
    void addSymetricPositive(int i, int j, double val);
    void addSymetricNegative(int i, int j, double val);

    void evaporatePositive(double rho);
    void evaporateNegative(double rho);
    void reduceAllNegative(double vnp, int cityCount);

    void initCounteraction(const int* counteraction, int count, int cityCount, double vnp);
    void printPositive(int count) const;
    void printNegative(int count) const;
};

#endif
