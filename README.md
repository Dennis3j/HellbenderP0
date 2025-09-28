# P0  2-Medians (1-D) Optimal Solution

## Invocation
P0 inputFileName

## Output
Single integer: size of the cluster that contains the smallest input value.

## Pseudocode (O(n^2))
read numbers X
if |X| < 2: error
sort X ascending
bestCost = +; bestK = 1
for k in 1..n-1:
  # low = X[0..k-1], high = X[k..n-1]
  mL = floor((0 + (k-1))/2); medL = X[mL]
  mH = floor((k + (n-1))/2); medH = X[mH]
  costL  = sum_{i=0..k-1}   |X[i] - medL|
  costH  = sum_{i=k..n-1}   |X[i] - medH|
  total = costL + costH
  if total < bestCost or (total == bestCost and k < bestK):
    bestCost = total; bestK = k
print bestK

## Correctness (sketch)
In 1-D under L1 (absolute) loss, optimal k-medians clusters are contiguous in the sorted order,
and each clusters best center is its median. Trying all n1 cuts yields the global optimum.

## Complexity
Time: sort O(n log n) + cost loops O(n^2) = O(n^2)
Space: O(n) (store input + sorted copy)

