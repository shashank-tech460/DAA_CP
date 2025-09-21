document.addEventListener('DOMContentLoaded', () => {
    const problemSelect = document.getElementById('problem');
    const fibonacciInput = document.getElementById('fibonacciInput');
    const knapsackInput = document.getElementById('knapsackInput');
    const lcsInput = document.getElementById('lcsInput');
    const editDistance = document.getElementById('editDistance');
    const coinChange = document.getElementById('coinChange');
    const matrixChain = document.getElementById('matrixChain');
    const subsetSum = document.getElementById('subsetSum');
    const lis = document.getElementById('lis');
    const form = document.getElementById('dpForm');
    const outputDiv = document.getElementById('output');

    // Show and hide inputs based on the selected problem
    problemSelect.addEventListener('change', (e) => {
        const selectedProblem = e.target.value;
        // Hide all problem inputs initially
        fibonacciInput.style.display = 'none';
        knapsackInput.style.display = 'none';
        lcsInput.style.display = 'none';
        editDistance.style.display = 'none';
        coinChange.style.display = 'none';
        matrixChain.style.display = 'none';
        subsetSum.style.display = 'none';
        lis.style.display = 'none';

        // Show the relevant input field based on the selected problem
        if (selectedProblem === 'fibonacci') {
            fibonacciInput.style.display = 'block';
        } else if (selectedProblem === 'knapsack') {
            knapsackInput.style.display = 'block';
        } else if (selectedProblem === 'lcs') {
            lcsInput.style.display = 'block';
        } else if (selectedProblem === 'editDistance') {
            editDistance.style.display = 'block';
        } else if (selectedProblem === 'coinChange') {
            coinChange.style.display = 'block';
        } else if (selectedProblem === 'matrixChain') {
            matrixChain.style.display = 'block';
        } else if (selectedProblem === 'subsetSum') {
            subsetSum.style.display = 'block';
        } else if (selectedProblem === 'lis') {
            lis.style.display = 'block';
        }
    });

    // Handle form submission
    form.addEventListener('submit', (e) => {
        e.preventDefault();
        const selectedProblem = problemSelect.value;

        let inputs = {};
        if (selectedProblem === 'fibonacci') {
            inputs.number = document.getElementById('fibonacciNumber').value;
        } else if (selectedProblem === 'knapsack') {
            inputs.weights = document.getElementById('knapsackWeights').value.split(',').map(Number);
            inputs.values = document.getElementById('knapsackValues').value.split(',').map(Number);
            inputs.capacity = document.getElementById('knapsackCapacity').value;
        } else if (selectedProblem === 'lcs') {
            inputs.string1 = document.getElementById('lcsString1').value;
            inputs.string2 = document.getElementById('lcsString2').value;
        } else if (selectedProblem === 'editDistance') {
            inputs.str1 = document.getElementById('edit-string1').value;
            inputs.str2 = document.getElementById('edit-string2').value;
        } else if (selectedProblem === 'coinChange') {
            inputs.coinD = document.getElementById('coin-denominations').value;
            inputs.coinA = document.getElementById('coin-amount').value;
        } else if (selectedProblem === 'matrixChain') {
            inputs.matrixD = document.getElementById('matrix-dimensions').value;
        } else if (selectedProblem === 'subsetSum') {
            inputs.set2 = document.getElementById('subset-set').value;
            inputs.setsum = document.getElementById('subset-sum').value;
        } else if (selectedProblem === 'lis') {
            inputs.lsArray = document.getElementById('lis-array').value;
        }

        fetch('/solve', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ problem: selectedProblem, inputs }),
        })
            .then((response) => response.json())
            .then((data) => {
                outputDiv.innerHTML = `Result: ${data.result}`;
                outputDiv.style.display = 'block';
            })
            .catch((error) => {
                outputDiv.innerHTML = `Error: ${error.message}`;
                outputDiv.style.display = 'block';
            });
    });
});
