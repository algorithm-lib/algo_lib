#include "test_helpers.hpp"
cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#[===[

Linear Algebra

]===] #

# Matrix
add_executable(matrix matrix.cpp)
add_test(NAME Matrix COMMAND matrix)
# Gaussian Elimination
add_executable(gaussian_elimination gaussian_elimination.cpp)
add_test(NAME Gaussian_Elimination COMMAND gaussian_elimination)

#[===[

Data Structure

]===] #

# Sparse Table
add_executable(sparse_table sparse_table.cpp)
add_test(NAME Sparse_Table COMMAND sparse_table)
# Monotonic Queue
add_executable(monotonic_queue monotonic_queue.cpp)
add_test(NAME Monotonic_Queue COMMAND monotonic_queue)
# BST
add_executable(bst bst.cpp)
add_test(NAME BST COMMAND bst)
# Cartesian Tree
add_executable(cartesian_tree cartesian_tree.cpp)
add_test(NAME Cartesian_Tree COMMAND cartesian_tree)
# Lazy Segment Tree
add_executable(lazy_segment_tree lazy_segment_tree.cpp)
add_test(NAME Lazy_Segment_Tree COMMAND lazy_segment_tree)
# Segment Tree
add_executable(segment_tree segment_tree.cpp)
add_test(NAME Segment_Tree COMMAND segment_tree)
# Inclusion-Exclusion 2D
add_executable(ie2d ie2d.cpp)
add_test(NAME Inclusion-Exclusion2D COMMAND ie2d)
# Skew Heap
add_executable(skew_heap skew_heap.cpp)
add_test(NAME Skew_Heap COMMAND skew_heap)
# Disjoint Sparse Table
add_executable(disjoint_sparse_table disjoint_sparse_table.cpp)
add_test(NAME Disjoint_Sparse_Table COMMAND disjoint_sparse_table)

#[===[

Number Theory

]===] #

# Pollard's Rho
add_executable(pollard_rho pollard_rho.cpp)
add_test(NAME Pollard_Rho COMMAND pollard_rho)
# Miller-Rabin
add_executable(miller_rabin miller_rabin.cpp)
add_test(NAME Miller_Rabin COMMAND miller_rabin)
# Baby Step Giant Step
add_executable(baby_step_giant_step baby_step_giant_step.cpp)
add_test(NAME Baby_Step_Giant_Step COMMAND baby_step_giant_step)
# Karatsuba
add_executable(karatsuba karatsuba.cpp)
add_test(NAME Karatsuba COMMAND karatsuba)
# FFT Multiplication
add_executable(fft_multiplication fft_multiplication.cpp)
add_test(NAME FFT_Multiplication COMMAND fft_multiplication)
# Long Multiplication
add_executable(long_multiplication long_multiplication.cpp)
add_test(NAME Long_Multiplication COMMAND long_multiplication)
# Binary Exponentiation
add_executable(binary_exponentiation binary_exponentiation.cpp)
add_test(NAME Binary_Exponentiation COMMAND binary_exponentiation)
# Trial Division
add_executable(trial_division trial_division.cpp)
add_test(NAME Trial_Division COMMAND trial_division)
# Binomial Coefficient
add_executable(binomial_coefficient binomial_coefficient.cpp)
add_test(NAME Binomial_Coefficient COMMAND binomial_coefficient)
# Chinese Remainder Theorem
add_executable(crt crt.cpp)
add_test(NAME CRT COMMAND crt)
# De Bruijn
add_executable(de_bruijn de_bruijn.cpp)
add_test(NAME De_Bruijn COMMAND de_bruijn)
# Euclid
add_executable(euclid euclid.cpp)
add_test(NAME Euclid COMMAND euclid)
# Sieve of Eratosthenes
add_executable(sieve_of_eratosthenes sieve_of_eratosthenes.cpp)
add_test(NAME Sieve_Of_Eratosthenes COMMAND sieve_of_eratosthenes)
# Segmented Sieve
add_executable(segmented_sieve segmented_sieve.cpp)
add_test(NAME Segmented_Sieve COMMAND segmented_sieve)

#[===[

Graph

]===] #

# DSU by rank
add_executable(dsu_rank union_find_by_rank.cpp)
add_test(NAME DSU_Rank COMMAND dsu_rank)
# DSU by size
add_executable(dsu_size union_find_by_size.cpp)
add_test(NAME DSU_Size COMMAND dsu_size)
# Kahn
add_executable(kahn kahn.cpp)
add_test(NAME Kahn COMMAND kahn)
# Topological sort
add_executable(topological_sort topological_sort.cpp)
add_test(NAME Topological_sort COMMAND topological_sort)
# Dijkstra
add_executable(dijkstra dijkstra.cpp)
add_test(NAME Dijkstra COMMAND dijkstra)
# Kruscal
add_executable(kruscal kruscal.cpp)
add_test(NAME Kruscal COMMAND kruscal)
# DFS
add_executable(dfs dfs.cpp)
add_test(NAME DFS COMMAND dfs)
# BFS
add_executable(bfs bfs.cpp)
add_test(NAME BFS COMMAND bfs)
# Bellman-Ford
add_executable(bellman_ford bellman_ford.cpp)
add_test(NAME Bellman_Ford COMMAND bellman_ford)
# Binary Lifting
add_executable(binary_lifting binary_lifting.cpp)
add_test(NAME Binary_Lifting COMMAND binary_lifting)
# Desopo-Pape
add_executable(desopo_pape desopo_pape.cpp)
add_test(NAME Desopo_Pape COMMAND desopo_pape)
# DAG SSSP
add_executable(dag_shortest_path dag_shortest_path.cpp)
add_test(NAME DAG_SSSP COMMAND dag_shortest_path)
# Kosaraju
add_executable(kosaraju kosaraju.cpp)
add_test(NAME Kosaraju COMMAND kosaraju)
# Cacti
add_executable(cacti cacti.cpp)
add_test(NAME Cacti COMMAND cacti)
# Edmonds Karp
add_executable(edmonds_karp edmonds_karp.cpp)
add_test(NAME Edmonds_Karp COMMAND edmonds_karp)
# Find cycles in a directed graph
add_executable(find_cycle_directed find_cycle_directed.cpp)
add_test(NAME Find_Cycle_Directed COMMAND find_cycle_directed)
# Find cycles in an undirected graph
add_executable(find_cycle_undirected find_cycle_undirected.cpp)
add_test(NAME Find_Cycle_Undirected COMMAND find_cycle_undirected)
# Floyd-Warshall
add_executable(floyd_warshall floyd_warshall.cpp)
add_test(NAME Floyd_Warshall COMMAND floyd_warshall)
# Boruvka
add_executable(boruvka boruvka.cpp)
add_test(NAME Boruvka COMMAND boruvka)
# Hopcroft-Karp
add_executable(hopcroft_karp hopcroft_karp.cpp)
add_test(NAME Hopcroft_Karp COMMAND hopcroft_karp)
# Hungarian
add_executable(hungarian hungarian.cpp)
add_test(NAME Hungarian COMMAND hungarian)

#[===[

String

]===] #

# Manacher
add_executable(manacher manacher.cpp)
add_test(NAME Manacher COMMAND manacher)
# Z Function
add_executable(z_function z_function.cpp)
add_test(NAME Z_Function COMMAND z_function)
# Aho Corasick
add_executable(aho_corasick aho_corasick.cpp)
add_test(NAME Aho_Corasick COMMAND aho_corasick)
# Trie / Prefix Tree
add_executable(trie trie.cpp)
add_test(NAME Trie COMMAND trie)
# Boyer-Moore
add_executable(boyer_moore boyer_moore.cpp)
add_test(NAME Boyer_Moore COMMAND boyer_moore)
# Levenstein Distance
add_executable(levenstein_distance levenstein_distance.cpp)
add_test(NAME Levenstein_Distance COMMAND levenstein_distance)
# Expression Parsing
add_executable(expression expression.cpp)
add_test(NAME Expression COMMAND expression)
# DP Regex
add_executable(dp_regex dp_regex.cpp)
add_test(NAME DP_Regex COMMAND dp_regex)
# Rabin-Karp
add_executable(rabin_karp rabin_karp.cpp)
add_test(NAME Rabin_Karp COMMAND rabin_karp)
# Rolling hash
add_executable(rolling_hash rolling_hash.cpp)
add_test(NAME Rolling_Hash COMMAND rolling_hash)
# LCS
add_executable(lcs lcs.cpp)
add_test(NAME LCS COMMAND lcs)

#[===[

Geometry

]===] #

# Monotone Chain
add_executable(monotone_chain monotone_chain.cpp)
add_test(NAME Monotone_Chain COMMAND monotone_chain)
# Circle
add_executable(circle circle.cpp)
add_test(NAME Circle COMMAND circle)

#[===[

Sorting

]===] #

# Mergesort
add_executable(merge_sort merge_sort.cpp)
add_test(NAME Mergesort COMMAND merge_sort)
# Bitonic sort
add_executable(bitonic_sort bitonic_sort.cpp)
add_test(NAME Bitonic_Sort COMMAND bitonic_sort)
# Counting sort
add_executable(counting_sort counting_sort.cpp)
add_test(NAME Counting_Sort COMMAND counting_sort)
# Quick sort
add_executable(quick_sort quick_sort.cpp)
add_test(NAME Quick_Sort COMMAND quick_sort)

#[===[

Tree

]===] #

# Diamater of a tree
add_executable(diameter diameter.cpp)
add_test(NAME Tree_Diameter COMMAND diameter)
# Center of a tree
add_executable(center center.cpp)
add_test(NAME Tree_Center COMMAND center)
# LCA
add_executable(lca lca.cpp)
add_test(NAME LCA COMMAND lca)
# Euler Tour
add_executable(euler_tour euler_tour.cpp)
add_test(NAME euler_tour COMMAND euler_tour)

#[===[

Misc

]===] #

# MEX
add_executable(mex mex.cpp)
add_test(NAME MEX COMMAND mex)
# Floodfill
add_executable(flood_fill flood_fill.cpp)
add_test(NAME Flood_Fill COMMAND flood_fill)
# Fast Prefix XOR
add_executable(fast_prefix_xor fast_prefix_xor.cpp)
add_test(NAME Fast_Prefix_XOR COMMAND fast_prefix_xor)
# Median of medians
add_executable(median_of_medians median_of_medians.cpp)
add_test(NAME Median_of_medians COMMAND median_of_medians)
# Parity of permutation
add_executable(parity_of_permutation parity_of_permutation.cpp)
add_test(NAME Parity_of_Permutation COMMAND parity_of_permutation)
# Derangement
add_executable(derangement derangement.cpp)
add_test(NAME Derangement COMMAND derangement)
# Huffman coding
add_executable(huffman huffman_coding.cpp)
add_test(NAME Huffman_Coding COMMAND huffman)
# Binary Search
add_executable(binary_search binary_search.cpp)
add_test(NAME Binary_Search COMMAND binary_search)
# Fisher-Yates
add_executable(fisher_yates fisher_yates.cpp)
add_test(NAME Fisher_Yates COMMAND fisher_yates)
# Sattoro
add_executable(sattoro_shuffle sattoro_shuffle.cpp)
add_test(NAME Sattoro_Shuffle COMMAND sattoro_shuffle)
# Rational Number
add_executable(rational rational.cpp)
add_test(NAME Rational_Number COMMAND rational)
# Hash
add_executable(hash hash_function.cpp)
add_test(NAME Hash_Function COMMAND hash)
