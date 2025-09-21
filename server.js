const express = require('express');
const bodyParser = require('body-parser');
const path = require('path');
const { exec } = require('child_process');
const app = express();

app.use(bodyParser.json());

// Serve the index.html at the root URL
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'public', 'index.html'));
});

// Serve other static files (CSS, JS)
app.use(express.static(path.join(__dirname, 'public')));

app.post('/solve', (req, res) => {
    const { problem, inputs } = req.body;
    let command = '';

    // Command construction based on the selected problem
    if (problem === 'fibonacci') {
        command = `dp_solver.exe fibonacci ${inputs.number}`;
    } else if (problem === 'knapsack') {
        command = `dp_solver.exe knapsack ${inputs.weights.join(',')} ${inputs.values.join(',')} ${inputs.capacity}`;
    } else if (problem === 'lcs') {
        command = `dp_solver.exe lcs ${inputs.string1} ${inputs.string2}`;
    } else if (problem === 'editDistance') {
        command = `dp_solver.exe editDistance "${inputs.str1}" "${inputs.str2}"`;
    } else if (problem === 'coinChange') {
        const denominations = inputs.coinD.split(',').map(Number).join(','); // Assumes comma-separated input
        const amount = inputs.coinA;
        command = `dp_solver.exe coinChange ${denominations} ${amount}`;
    } else if (problem === 'matrixChain') {
        const dimensions = inputs.matrixD.split(',').map(Number);
        const size = dimensions.length;  // Get the number of dimensions
        const dimensionsString = dimensions.join(',');
        command = `dp_solver.exe matrixChain ${dimensionsString} ${size}`;
    } else if (problem === 'subsetSum') {
        const set = inputs.set2.split(',').map(Number).join(','); // Assumes comma-separated set input
        const sum = inputs.setsum;
        command = `dp_solver.exe subsetSum ${set} ${sum}`;
    } else if (problem === 'lis') {
        const array = inputs.lsArray.split(',').map(Number).join(','); // Assumes comma-separated array input
        command = `dp_solver.exe lis ${array}`;
    }

    // Execute the C program with the constructed command
    exec(command, (error, stdout, stderr) => {
        if (error) {
            console.error(`Execution Error: ${error.message}`);
            console.error(`Stderr: ${stderr}`);
            return res.status(500).json({ result: 'Error occurred', error: error.message });
        }
        res.json({ result: stdout.trim() });
    });
});

// Start the server on port 3000
app.listen(3000, () => {
    console.log('Server is running on port 3000');
});
