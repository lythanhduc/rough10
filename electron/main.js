
const { app, BrowserWindow } = require('electron');

function createWindow() {
    const mainWindow = new BrowserWindow({
        width: 1280,
        height: 800,
        webPreferences: {
            contextIsolation: true,
            nodeIntegration: false
        }
    });

    mainWindow.loadURL('http://localhost:3000/game.html');

    mainWindow.webContents.on('did-finish-load', () => {
        mainWindow.webContents.executeJavaScript(`
            const canvas = document.getElementById('canvas');

            function fitGame() {
                if (!canvas) return;

                const fullscreen = !!document.fullscreenElement;

                if (fullscreen) {
                    const scale = Math.min(
                        window.innerWidth / 1920,
                        window.innerHeight / 1080
                    );

                    canvas.style.setProperty(
                        'width',
                        (1920 * scale) + 'px',
                        'important'
                    );

                    canvas.style.setProperty(
                        'height',
                        (1080 * scale) + 'px',
                        'important'
                    );
                } else {
                    canvas.style.setProperty('width', '100%', 'important');
                    canvas.style.setProperty('height', 'auto', 'important');
                }
            }

            fitGame();

            window.addEventListener('resize', fitGame);
            document.addEventListener('fullscreenchange', fitGame);
        `);
    });
}

app.whenReady().then(createWindow);

app.on('window-all-closed', () => {
    if (process.platform !== 'darwin') {
        app.quit();
    }
});
