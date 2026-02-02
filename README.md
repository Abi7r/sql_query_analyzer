# SQL Query Analyzer

A lightweight C-based command-line tool that parses SQL SELECT queries and provides execution strategy analysis, complexity scoring, and optimization recommendations.

## Features

- **Query Parsing**: Extracts tables, columns, WHERE clauses, and JOIN operations
- **Execution Strategy Prediction**: Identifies index scan vs full table scan scenarios
- **Complexity Scoring**: Rates queries on a 1-10 scale based on performance factors
- **Optimization Recommendations**: Suggests indexing strategies and query improvements

## Demo
```
Query Type:        SELECT
Target Table:      students
Columns:           name, age
Column Count:      2
Filter (WHERE):    age > 18

Complexity Score:  3/10
Complexity Level:  EXCELLENT
Expected Speed:    Very Fast
```

## How to Run

### Compile
```bash
gcc query_a.c -o query_analyzer
```

### Run
**Linux/Mac:**
```bash
./query_analyzer
```

**Windows:**
```bash
query_analyzer.exe
```

## Sample Queries

The tool comes with 4 test queries:
1. Simple filtered query with WHERE clause
2. SELECT * from single table
3. Complex JOIN with filtering
4. Aggregate function with WHERE clause

## Technical Details

- **Language:** C
- **Key Concepts:** String parsing, tokenization, query optimization
- **Libraries:** Standard C library only (stdio.h, string.h, ctype.h)

## What I Learned

This project helped me understand:
- PostgreSQL query execution internals
- How databases decide between index scans and table scans
- The importance of proper indexing for query performance
- C string manipulation and parsing techniques
- Query complexity estimation algorithms

## Future Enhancements

- Support for INSERT, UPDATE, DELETE queries
- Subquery analysis
- Integration with actual PostgreSQL EXPLAIN output
- Cost estimation based on table statistics

## Author

Built as part of preparation for PostgreSQL Developer roles, demonstrating understanding of database internals and system programming.

## License

MIT License - Free to use for learning and portfolio purposes
