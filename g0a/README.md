# G0a — repetition codes, n = 3 and n = 5

Each shot starts from logical bit 0. Every copy flips independently with probability p. Majority vote decodes the block, and a decoded 1 counts as a logical error. One million shots per (n, p). Generator: `std::mt19937_64` seeded with 12345, draws from `std::bernoulli_distribution`.

Closed forms: n = 3 is `3p^2 - 2p^3`. n = 5 is `10p^3(1-p)^2 + 5p^4(1-p) + p^5`. A column `ok` is 1 when the measured rate sits inside three binomial standard errors of that formula.

Build:

```
g++ -O2 -std=c++17 rep.cpp -o rep
```

## Output

```
p meas3 form3 meas5 form5 ok3 ok5
0.01 0.00026200 0.00029800 0.00000800 0.00000985 1 1
0.05 0.00715400 0.00725000 0.00111900 0.00115813 1 1
0.10 0.02829000 0.02800000 0.00881500 0.00856000 1 1
0.20 0.10394600 0.10400000 0.05810200 0.05792000 1 1
0.30 0.21606300 0.21600000 0.16359500 0.16308000 1 1
0.40 0.35232000 0.35200000 0.31748200 0.31744000 1 1
0.50 0.49967000 0.50000000 0.50034300 0.50000000 1 1
0.60 0.64814300 0.64800000 0.68256800 0.68256000 1 1
0.70 0.78298800 0.78400000 0.83756600 0.83692000 1 1
0.90 0.97185100 0.97200000 0.99144100 0.99144000 1 1
```
