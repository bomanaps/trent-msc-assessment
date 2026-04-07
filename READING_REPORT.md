# Paper Reading Report

**Submitted by:** Mercy Boma Naps-Nkari
**Papers reviewed:**
1. Bin Guo and Emil Sekerinski. *Simplified Algorithms for Order-Based Core Maintenance.* The Journal of Supercomputing, Vol. 80, No. 13, pp. 19592–19623, 2024. (arXiv:2201.07103)
2. Bin Guo and Emil Sekerinski. *Parallel Order-Based Core Maintenance in Dynamic Graphs.* Proceedings of the 52nd International Conference on Parallel Processing (ICPP 2023), pp. 122–131. (arXiv:2210.14290)

---

## Paper 1: Simplified Algorithms for Order-Based Core Maintenance

### Summary

This paper addresses the problem of maintaining k-core decomposition efficiently in dynamic graphs — that is, graphs that continuously change over time through edge insertions and removals. As stated in the paper, k-core decomposition is widely used in many real-world applications such as biology, social networks, community detection, ecology, and information spreading, and its wide applicability is made possible by its linear time complexity on static graphs. The challenge the paper tackles is that in many of these applications, the underlying graph does not stay fixed — it changes continuously — and recomputing the entire k-core decomposition from scratch each time an edge changes is too expensive.

The specific problem the paper works on is called the **core maintenance problem**: given a dynamic graph where an edge is inserted or removed, update the core numbers of all affected vertices efficiently without recomputing everything. A key observation the authors rely on is that when a single edge is inserted or deleted, only a small subset of vertices can possibly change their core numbers, and these vertices form a connected subgraph. Rather than searching the entire graph, a good algorithm focuses only on that subset.

The state-of-the-art approach at the time of this paper was the **Order algorithm**, which maintained a structure called the **k-order** — a total ordering of all vertices consistent with their core numbers — to reduce the search space compared to the older Traversal-based approach. However, the authors note that the existing order-based method was complicated for understanding and implementation, and its correctness had not been formally discussed. This gap motivated the simplified approach presented in this paper.

The central contribution is to introduce the **classical Order Data Structure (OM data structure)** to explicitly maintain the k-order. Before this work, the k-order was maintained using two specialised structures: structure A (double linked lists combined with balanced binary search trees) and structure B (double linked lists combined with heaps), both requiring worst-case O(log|V|) time per operation and being complicated to implement. The classical Order Data Structure supports insertion, deletion, and order-comparison operations each in **amortised O(1) time**, which is both simpler and more efficient.

The paper presents two main algorithms:

**Simplified Insertion Algorithm:** When an edge (u, v) is inserted, the algorithm starts from the vertex with the smaller core number and traverses vertices with the same core number K in k-order. For each visited vertex w in V+, the algorithm evaluates whether w.d* + w.d+ > K, where d* counts qualified neighbours already promoted and d+ counts potential candidates. A vertex is added to V* — the set of vertices whose core number will increase by 1 — if and only if this condition holds. When all relevant vertices have been visited, the vertices in V* have their core numbers increased by 1 and the Order Data Structure is updated accordingly.

The authors prove in **Theorem 4.5** that the time complexity of this algorithm is **O(|E+| · log|E+|)** in the worst case, where |E+| is the number of adjacent edges for all vertices in V+. This is because vertices in V+ are traversed at most once in O(|E+|) time, and a min-priority queue Q — implemented as a min-heap — holds at most |E+| entries, requiring O(|E+| · log|E+|) time to process. The space complexity is **O(n)** in the worst case (Theorem 4.6), which the authors derive as O(3n + 2n + 2n + 2n + 2n) = O(n) by accounting for the Order Data Structure and all auxiliary arrays.

**Simplified Removal Algorithm:** When an edge (u, v) is removed, the algorithm updates a value called **mcd (modified core degree)** for both u and v. The mcd of a vertex v is used to identify V*, the set of vertices whose core number will decrease. When an edge is removed, both u.mcd and v.mcd are updated, which may propagate to adjacent vertices. When the propagation terminates, all vertices u with u.mcd < u.core are added to V*, and their core numbers are decreased by 1. Compared with the traversal removal algorithm, the order-based removal algorithm additionally maintains the order for all vertices in V*: all vertices in V* with core number k are deleted from O_k and appended to O_{k-1} in the corresponding k-order.

The authors prove in **Theorem 4.7** that the time complexity is **O(Deg(G) + |E*|)** in the worst case, where Deg(G) is the degree of the graph and |E*| relates to the affected subgraph. The space complexity is **O(n)** (Theorem 4.8), derived as O(n + 4n + n + n) = O(n), accounting for the mcd array, the Order Data Structure, the propagation queue, and the V* array.

Beyond single-edge operations, the paper also discusses a **simplified batch insertion approach** for processing multiple edge insertions simultaneously rather than one at a time, which is useful for applications where edges arrive in bursts.

The experimental evaluation was conducted on **12 real and synthetic graphs** containing up to billions of vertices. Compared to the existing order-based method, the simplified approach achieves speedups of up to **7.7x for edge insertion** and **9.7x for edge removal**. The authors explicitly note that one major advantage of the simplified approach is that it is easy to parallelise, framing this paper as a preparation step for parallel k-core maintenance addressed in their follow-up work.

---

### Advantages

**1. Improved worst-case time complexity through the Order Data Structure.**
The adoption of the classical OM data structure brings each order operation down to amortised O(1) time. The prior state-of-the-art order-based method used two separate structures (A and B), both requiring O(log|V|) per operation. This improvement directly reduces the dominant cost in maintaining the k-order after each edge change, resulting in the observed speedups of up to 7.7x and 9.7x.

**2. Simplicity and ease of implementation.**
The authors explicitly state that the prior order-based method was complicated for understanding and implementation. By basing the algorithm on the classical Order Data Structure, the paper makes the algorithm intuitive to understand and implement. This reduces the risk of implementation errors and makes the work easier to extend.

**3. Formal correctness argumentation.**
The existing order-based method lacked formal correctness proofs. This paper provides formal correctness arguments for both the insertion and removal algorithms, backed by theorems with step-by-step derivations (Theorems 4.5 through 4.8). This increases confidence in the algorithm's behaviour across all inputs, including edge cases.

**4. Support for batch insertion.**
The paper extends the single-edge insertion algorithm to handle multiple edge insertions simultaneously. This is practically relevant because many real-world dynamic graph applications receive edges in bursts rather than one at a time.

**5. Strong experimental validation on large-scale graphs.**
The experiments cover 12 real and synthetic graphs including graphs with billions of vertices. This breadth of evaluation strengthens the claim that the improvements hold across different graph structures and sizes, not just on specially constructed inputs.

**6. Lays the foundation for parallelisation.**
As the authors themselves note, the simplified approach is easy to parallelise. By making the algorithm's structure transparent and clean, this paper creates a solid base that directly enables the parallel algorithm developed in Paper 2.

---

### Disadvantages

**1. The algorithm remains sequential.**
Despite its improvements, this paper presents a sequential algorithm. For applications requiring processing of extremely high volumes of edge updates in real time, a single thread will eventually become a bottleneck. The authors acknowledge this limitation by framing Paper 2 as the natural next step.

**2. The OM data structure introduces amortised rather than worst-case O(1) operations.**
The amortised O(1) guarantee means that individual operations may occasionally be more expensive due to periodic rebalancing or relabelling within the structure. For workloads with strict per-operation latency requirements, this unpredictability could be a concern.

**3. Space complexity of O(n) may be significant for very large graphs.**
Both the insertion and removal algorithms have O(n) space complexity. For graphs with billions of vertices, storing billions of order entries in the OM data structure requires significant memory. The paper does not analyse memory usage experimentally on the largest tested graphs.

**4. Batch deletion is not addressed.**
The paper discusses batch insertion but presents no equivalent batch deletion approach. In many real-world dynamic graph scenarios, deletions occur just as frequently as insertions. The asymmetry leaves an important gap in the completeness of the approach for deletion-heavy workloads.

**5. Correctness proofs are not machine-verified.**
While the paper provides formal correctness arguments — an improvement over the prior method — these are hand-written mathematical proofs rather than machine-checked proofs. The possibility of subtle logical errors cannot be fully excluded without mechanised verification.

**6. The evaluation does not isolate individual contributions.**
The experiments compare the simplified approach against the prior order-based method as a whole. It is not clear from the results how much of the speedup comes specifically from the OM data structure versus other simplifications in the algorithm design. An ablation study would have been informative.

---

### Potential Improvements

**1. Parallelisation.** The most natural extension — pursued directly in Paper 2 — is to parallelise the simplified order-based algorithm to exploit multi-core processors. The clean structure of the simplified algorithm makes identifying independent subsets of work tractable.

**2. Batch deletion.** Developing a symmetric batch deletion algorithm using the same Order Data Structure framework would make the approach complete for both insertion-heavy and deletion-heavy workloads.

**3. Extension to directed and weighted graphs.** The algorithms are designed for undirected, unweighted graphs. Many real-world graphs are directed or have edge weights. Adapting the k-order framework to directed core decomposition or weighted k-core models would substantially broaden the applicability of the approach.

**4. Distributed memory implementation.** For graphs too large to fit on a single machine, a distributed-memory version using message-passing would be required. Adapting the Order Data Structure to a distributed setting where each machine holds only a partition of the graph is a non-trivial open problem this work does not address.

**5. Average-case complexity analysis.** The complexity theorems in the paper are worst-case bounds. An average-case analysis on realistic random graph models would give a more complete picture of typical performance and complement the empirical results.

**6. Machine-verified proofs.** Formalising the correctness proofs in a proof assistant such as Isabelle or Coq would fully close the correctness gap that was identified as a weakness of the prior method and motivate this paper.

---

## Paper 2: Parallel Order-Based Core Maintenance in Dynamic Graphs

### Summary

This paper addresses the same core maintenance problem — maintaining k-core decompositions in dynamic graphs where edges are continuously inserted or removed — but focuses on **parallelising** the core maintenance algorithm to exploit multi-core processors. While Paper 1 simplified the sequential Order-based approach, this paper builds directly on that foundation to produce the first parallel core maintenance algorithm derived from the Order method.

The starting motivation is stated clearly by the authors: there are two main sequential algorithms for core maintenance, Traversal and Order, and the Order algorithm significantly outperforms the Traversal algorithm over all tested graphs, with up to **2,083x speedups**. Despite this, to the best of the authors' knowledge, all existing parallel approaches are based on the Traversal algorithm. The reason is that all prior parallel core maintenance methods have a fundamental limitation: their parallelism exists only for affected vertices with **different core numbers**. When all affected vertices share the same core number — a scenario that arises frequently in real-world graphs — these parallel methods reduce to sequential execution. The authors identify this as the critical gap that their work fills.

The paper proposes the **Parallel-Order algorithm**: a parallel core maintenance algorithm that always has parallelism, even for graphs where all vertices have the same core numbers. The key mechanism that enables this is the k-order itself. Because the k-order provides a total linear ordering of vertices, the algorithm can identify vertices that are sufficiently independent in the ordering to be processed in parallel, regardless of whether they share the same core number.

Two important structural concepts are introduced in the parallel algorithms:

**Joint Edge Set:** The paper discovers a structure called the joint edge set, whose insertions or deletions cause each vertex's core number to change by at most one. Specifically, the joint edge set mainly contains all superior edges associated with high superior-degree vertices, as long as these vertices are 3+-hop independent. Because all edges in the joint edge set can be processed in one parallel iteration, this discovery significantly increases parallelism and reduces processing time.

**Matching Edge Set:** The paper also identifies that if the inserted or deleted edges form a matching — a set of edges with no shared endpoints — the core number update with respect to each inserted or deleted edge can be handled in parallel. This observation provides a complementary basis for parallelism.

The synchronisation strategy is a critical design choice. Rather than locking all accessed edges — which would create excessive contention since graphs typically contain far more edges than vertices — the Parallel-Order algorithm **only locks vertices in the affected set**. The authors demonstrate that this selective vertex-locking strategy is fundamentally more efficient for dynamic core maintenance. For the Order operations themselves, a **lock-free mechanism** is adopted, allowing any pair of order comparisons to execute completely in parallel. This is achieved by maintaining an **Order Snapshot**: a guarantee that the labels of all items in the Order Data Structure always indicate their correct order, even when many relabelling procedures are triggered simultaneously. Because the Order Snapshot is always maintained, no locking is needed when two threads compare item labels in parallel.

The experimental evaluation was conducted on a **64-core machine** (AMD Ryzen Threadripper 3990X) using **real-world, temporal, and synthetic graphs**. For inserting and removing batches of **100,000 edges** using **16 parallel workers**, the Parallel-Order algorithm achieves up to **289x speedup for insertions** and **10x speedup for deletions** compared to the most efficient existing parallel method. The paper also reports that the new algorithms can outperform single-edge processing algorithms by up to **four orders of magnitude**. The paper consists of 17 pages with 7 figures and 2 tables in its arXiv version.

---

### Advantages

**1. Parallelism is maintained regardless of core number distribution.**
The most fundamental advantage is that this work solves the critical failure mode of all prior parallel core maintenance algorithms. Existing Traversal-based parallel methods derive independent work by distributing vertices of different core numbers to different threads. When all affected vertices share the same core number, there is nothing to distribute — parallelism collapses entirely. The Parallel-Order algorithm derives independent work from the k-order positions of vertices, which always yields parallelisable subsets regardless of core number values.

**2. Outstanding insertion speedup of up to 289x.**
The experimental results demonstrate up to 289x speedup for insertions over the prior best parallel method. This is an extraordinary practical improvement that directly translates to real-time capabilities for high-throughput dynamic graph applications.

**3. Built on a formally grounded sequential foundation.**
Because this paper builds directly on the simplified algorithm from Paper 1, it inherits its formal correctness arguments and clean structure. The well-understood sequential base makes it easier to reason about the parallel version's correctness and to identify where synchronisation is truly needed.

**4. Lock-free Order operations enable maximum parallelism for comparisons.**
The lock-free mechanism for Order comparisons, enabled by the Order Snapshot invariant, means that comparing vertex positions in the k-order introduces zero contention between threads. This is a technically elegant solution that removes a potential bottleneck in parallel execution.

**5. Selective vertex locking reduces synchronisation overhead.**
Locking vertices rather than edges is well-motivated: since graphs typically have many more edges than vertices, edge-level locking would create far more contention. By locking only the smaller set of affected vertices, the algorithm achieves high concurrency while ensuring correctness.

**6. Substantial improvement over single-edge methods.**
The paper reports that the algorithms can outperform single-edge processing algorithms by up to four orders of magnitude. This demonstrates that the batch-parallel approach represents a qualitatively different performance level, not merely an incremental improvement.

---

### Disadvantages

**1. The deletion speedup (10x) is substantially lower than the insertion speedup (289x).**
The large gap between insertion and deletion performance is a notable limitation. Deletion is harder to parallelise because removing an edge can trigger cascading decreases in core numbers that propagate in an irregular pattern through the graph, creating more data dependencies between vertices. The paper reports this asymmetry but does not fully resolve it.

**2. Performance degrades with excessive workers due to contention.**
The paper acknowledges that speedups occasionally plateau or reverse when using excessive numbers of workers, due to contention on shared data structures. The algorithm does not scale linearly with the number of cores, and the point at which adding more workers stops helping depends on the specific graph and workload.

**3. Shared-memory architecture only.**
The Parallel-Order algorithm is designed for a single multi-core machine with shared memory. It does not address the distributed-memory setting required for graphs that are too large for a single machine.

**4. Primary results use 16 out of 64 available cores.**
The headline results are reported with 16 workers on a 64-core machine. It is not fully clear from the publicly available information whether the algorithm scales well to all 64 cores, or whether lock contention becomes a bottleneck at higher core counts.

**5. The lock-free Order Snapshot mechanism adds implementation complexity.**
While the lock-free Order comparison is elegant in principle, maintaining the Order Snapshot invariant under concurrent insertions and rebalancing requires careful implementation. The complexity of this mechanism could introduce subtle concurrency bugs that are difficult to detect through testing.

**6. Specific datasets used in experiments are not fully described in the abstract.**
The paper states that experiments are conducted over real-world, temporal, and synthetic graphs, but the specific dataset names are not surfaced in the publicly accessible portions of the paper. Without knowing the exact graphs evaluated, it is harder to assess whether the results generalise to all graph types and structures.

---

### Potential Improvements

**1. Extension to distributed-memory systems.** The most impactful extension would be to adapt the Parallel-Order algorithm to a distributed-memory environment using MPI. This would require partitioning the graph across machines and designing a protocol for coordinating k-order updates across machines — a significant but important open problem for truly large-scale graphs.

**2. Improving deletion parallelism.** Given the large gap between insertion and deletion speedups, targeted research into improving the parallel deletion algorithm is a clear opportunity. Possible directions include designing specialised data structures for deletion-specific patterns or restructuring the deletion problem to expose more independent subproblems.

**3. GPU-based implementation.** GPUs provide thousands of lightweight cores suited to graph traversal workloads. Porting the Parallel-Order algorithm to a GPU using CUDA could yield further significant improvements, though the irregular memory access patterns of graph algorithms present known challenges on GPU architectures.

**4. Fully concurrent Order Data Structure for better scaling.** The authors' companion paper (arXiv:2208.07800) addresses the challenge of making the Order Data Structure safe for concurrent access. Tighter integration of a fully concurrent OM data structure would likely reduce contention at higher worker counts and improve scaling toward the full 64 cores available on the test machine.

**5. Adaptive parallelism based on batch size and graph structure.** For small batches of edge changes, the overhead of parallel coordination may outweigh the benefits of multi-threading. An adaptive mechanism that dynamically switches between sequential and parallel execution based on estimated workload would make the algorithm more robust across diverse deployment scenarios.

**6. Formal parallel complexity analysis.** The paper shows that the parallel version maintains the same asymptotic work as the sequential simplified algorithm. However, a formal analysis of the parallel time complexity — specifically the span and work in a PRAM or fork-join model — would provide a rigorous theoretical foundation for the observed speedup results.

**7. Integration with streaming graph platforms.** Deploying the Parallel-Order algorithm within a streaming graph processing framework such as Apache Flink would demonstrate its practical value in production environments and expose engineering challenges not addressed by a standalone implementation.

---

## Relationship Between the Two Papers

Reading both papers together, I can see a clear and deliberate research progression. Paper 1 identifies the weaknesses of the existing order-based approach — it is complicated, lacks formal correctness proofs, and is suboptimal in worst-case complexity — and addresses all three issues by introducing the classical Order Data Structure. The resulting simplified algorithm is faster, easier to understand, and formally justified. Importantly, the authors of Paper 1 explicitly state that one major advantage of the simplified approach is that it is easy to parallelise, and they frame Paper 1 as a preparation step for parallel k-core maintenance.

Paper 2 delivers exactly that next step. It takes the simplified Order-based foundation and constructs a parallel algorithm on top of it, introducing the joint edge set, the matching edge set, selective vertex locking, and the lock-free Order Snapshot mechanism to achieve parallelism that is not only effective in practice but universally available — including in the degenerate case of uniform core numbers that breaks all prior parallel approaches.

Together, the two papers form a complete two-stage research contribution: Paper 1 simplifies and formalises the sequential method; Paper 2 parallelises it. Both are authored by the same team, and both are linked by the Order Data Structure as the central technical thread running through the entire line of work.
