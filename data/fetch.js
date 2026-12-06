
document.addEventListener("DOMContentLoaded", () => {
	loadData();
});

async function loadData() {
	const output = document.getElementById("output");

	try {
		const response = await fetch("/api/data");

		if (!response.ok) {
			throw new Error("HTTP " + response.status);
		}

		const data = await response.json();
		data.players.forEach(player => {
			output.textContent += player.name + " ";
			output.textContent += player.score + " ";
			output.textContent += player.totalQuestions + " ";
			output.textContent += "\n";
		});
	} catch (error) {
		output.textContent = error.message;
	}
}