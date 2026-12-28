async function search(mode, inputId, resultId) {
    const q = document.getElementById(inputId).value.trim().toLowerCase();
    // Autocomplete sends the whole text, spell check only the last word
    const sent = mode === "spell" ? q.split(/\s+/).pop() : q;
    const result = document.getElementById(resultId);

    if (!q) {
        result.textContent = "Suggestions will appear here.";
        return;
    }

    try {
        const startTime = performance.now();
        const response = await fetch(`/api/${mode}?q=${encodeURIComponent(sent)}`);
        const data = await response.json();
        const endTime = performance.now();
const responseTime = endTime - startTime;

updatePerformance(mode, responseTime);

        if (!response.ok) throw new Error(data.error);

        if (data.length) {
    result.innerHTML = data.map(word =>
        `<button class="suggestion-btn" type="button">${word}</button>`
    ).join(" ");

    result.querySelectorAll(".suggestion-btn").forEach(button => {
        button.addEventListener("click", () => {
            const input = document.getElementById(inputId);
            const typed = input.value.trim();
            input.value = button.textContent.startsWith(typed.toLowerCase())
                ? button.textContent
                : typed.replace(/\S+$/, button.textContent);

updateHistory(button.textContent);

result.textContent = "Selected: " + button.textContent;
        });
    });
} else {
    result.textContent = "No suggestions found.";
}

    } catch (error) {
        result.textContent = "Error: " + error.message;
    }
}

// Autocomplete while typing
document.getElementById("autoInput").addEventListener("input", () => {
    search("autocomplete", "autoInput", "autoResult");
});

let spellTimer;

document.getElementById("spellInput").addEventListener("input", () => {
    clearTimeout(spellTimer);

    spellTimer = setTimeout(() => {
        search("spell", "spellInput", "spellResult");
    }, 500);
});

// Spell correction button
document.getElementById("spellBtn").addEventListener("click", () => {
    search("spell", "spellInput", "spellResult");
});

// Autocomplete button
document.getElementById("autoBtn").addEventListener("click", () => {
    search("autocomplete", "autoInput", "autoResult");
});
let history = JSON.parse(localStorage.getItem("searchHistory")) || [];

function updateHistory(word) {
    history = history.filter(item => item !== word);
    history.unshift(word);

    if (history.length > 10) {
        history.pop();
    }

    localStorage.setItem("searchHistory", JSON.stringify(history));
    displayHistory();
}

function displayHistory() {
    const list = document.getElementById("historyList");

    list.innerHTML = history.length
        ? history.map(word => `<li>${word}</li>`).join("")
        : "<li>No searches yet.</li>";
}

document.getElementById("clearHistory").addEventListener("click", () => {
    history = [];
    localStorage.removeItem("searchHistory");
    displayHistory();
});

displayHistory();

let autoCount = 0;
let spellCount = 0;
let totalTime = 0;
let totalSearches = 0;

function updatePerformance(mode, time) {
    if (mode === "autocomplete") {
        autoCount++;
    } else {
        spellCount++;
    }

    totalTime += time;
    totalSearches++;

    document.getElementById("autoCount").textContent = autoCount;
    document.getElementById("spellCount").textContent = spellCount;
    document.getElementById("avgTime").textContent =
        (totalTime / totalSearches).toFixed(2) + " ms";
}

const chartCanvas = document.getElementById("algorithmChart");

new Chart(chartCanvas, {
    type: "bar",
    data: {
        labels: ["Trie search", "Linear scan", "DP distance", "Recursive distance"],
        datasets: [{
            label: "Measured running time on a test machine",
            data: [0.63, 4.64, 0.24, 35.2],
            backgroundColor: ["#4267d5", "#91b7ff", "#4267d5", "#91b7ff"]
        }]
    },
    options: {
        responsive: true,
        scales: {
            y: {
                type: "logarithmic",
                title: { display: true, text: "microseconds (log scale)" }
            }
        }
    }
});

document.getElementById("downloadHistory").addEventListener("click", () => {
    if (history.length === 0) {
        alert("No search history available!");
        return;
    }

    const content = history.join("\n");

    const blob = new Blob([content], {
        type: "text/plain"
    });

    const link = document.createElement("a");
    link.href = URL.createObjectURL(blob);
    link.download = "search-history.txt";

    link.click();

    URL.revokeObjectURL(link.href);
});