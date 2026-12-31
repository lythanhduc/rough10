const express = require('express');
const path = require('path');
require('dotenv').config();

const connectDB = require('./database');
const Score = require('./models/score');

const app = express();
const PORT = 3000;

app.use(express.json());

// Serve the compiled game files
app.use(express.static(path.join(__dirname, '../public')));

// Test route
app.get('/', (req, res) => {
    res.send('Raylib game server is running!');
});

// Submit a score
app.post('/leaderboard', async (req, res) => {
    try {
        const { name, score } = req.body;

        // Validate the submitted data
        if (
            typeof name !== 'string' ||
            name.trim().length === 0 ||
            name.trim().length > 12 ||
            !Number.isSafeInteger(score) ||
            score < 0
        ) {
            return res.status(400).json({
                accepted: false,
                message: 'Invalid name or score.'
            });
        }

        // Retrieve the current top 10 scores
        const topScores = await Score.find()
            .sort({ score: -1, createdAt: 1 })
            .limit(10);

        // Reject scores that don't qualify
        if (topScores.length === 10 && score <= topScores[9].score) {
            return res.json({
                accepted: false,
                message: 'Score did not qualify for the leaderboard.'
            });
        }

        // Save the new score
        await Score.create({
            name: name.trim(),
            score: score
        });

        // Keep only the top 10 entries
        const updatedTopScores = await Score.find()
            .sort({ score: -1, createdAt: 1 })
            .limit(10);

        await Score.deleteMany({
            _id: { $nin: updatedTopScores.map(entry => entry._id) }
        });

        res.status(201).json({
            accepted: true,
            message: 'Score submitted successfully!'
        });

    } catch (error) {
        console.error('Score submission error:', error);
        res.status(500).json({ message: 'Server error.' });
    }
});

// Retrieve the top 10 scores
app.get('/leaderboard', async (req, res) => {
    try {
        const limit = Math.min(
            Math.max(parseInt(req.query.limit, 10) || 10, 1),
            10
        );

        const scores = await Score.find()
            .sort({ score: -1, createdAt: 1 })
            .limit(limit);

        const leaderboard = scores.map((entry, index) => ({
            rank: index + 1,
            name: entry.name,
            score: entry.score,
            createdAt: entry.createdAt
        }));

        res.json(leaderboard);

    } catch (error) {
        console.error('Leaderboard retrieval error:', error);
        res.status(500).json({ message: 'Server error.' });
    }
});

// Connect to MongoDB before starting the server
async function startServer() {
    await connectDB();

    app.listen(PORT, () => {
        console.log(`Server running at http://localhost:${PORT}`);
    });
}

startServer();
