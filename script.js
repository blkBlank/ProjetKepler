// Facteur de mise à l'échelle métrique (1 unité 3D = 1e9 mètres / 1 million de kilomètres)
const METRIC_SCALE = 1e9;


const GRAPHICS_CONFIG = {
    sizes: { 
        soleil: 24.0,    // Très massif
        terre: 0.22,     // Grossie au maximum avant de toucher la Lune
        lune: 0.07,     // Doublée
        mercure: 0.08,   // Presque doublée
        venus: 0.21,     // Presque doublée
        mars: 0.12,      // Presque doublée
        jupiter: 2.46,   // Doublée
        saturne: 2.08,   // Doublée
        uranus: 0.88,    // Doublée
        neptune: 0.85    // Doublée
    },
    colors: { soleil: 0xffb900, terre: 0x2575fc, lune: 0x94a3b8, mercure: 0x64748b, venus: 0xe2e8f0, mars: 0xef4444, jupiter: 0xf59e0b, saturne: 0xfef08a, uranus: 0x06b6d4, neptune: 0x3b82f6 }
};

// Variables de couplage
let scene, camera, renderer, controls;
let jsonSimulationSet = null;
let activeMeshes = {};
let activeTraceLines = {};
let totalMatrixSteps = 0;
let executionPointer = 0;
let engineIsRunning = false;
let structuralSpeedMultiplier = 1;
let currentFocusTarget = 'soleil';

// Éléments du DOM UI cache
const domDropzone = document.getElementById('dropzone');
const domFileInput = document.getElementById('json-file-input');
const domFileLabel = document.getElementById('file-label');
const domBtnPlayback = document.getElementById('btn-playback');
const domBtnReset = document.getElementById('btn-reset');
const domSpeedSlider = document.getElementById('speed-slider');
const domSpeedVal = document.getElementById('speed-val');
const domTimelineSlider = document.getElementById('timeline-slider');
const domTimelinePct = document.getElementById('timeline-pct');
const domCameraSelect = document.getElementById('camera-focus-select');
const domChkOrorbits = document.getElementById('chk-orbits');
const domLoaderOverlay = document.getElementById('loader-overlay');

// Télémétrie DOM
const domTelDays = document.getElementById('telemetry-days');
const domTelCount = document.getElementById('telemetry-count');
const domTelSteps = document.getElementById('telemetry-steps');

function initGraphicsEngine() {
    const container = document.getElementById('canvas-container');

    scene = new THREE.Scene();
    scene.background = new THREE.Color(0x040508);


    camera = new THREE.PerspectiveCamera(45, window.innerWidth / window.innerHeight, 0.1, 50000);
    camera.position.set(0, 450, 950);

    renderer = new THREE.WebGLRenderer({ antialias: true, powerPreference: "high-performance" });
    renderer.setSize(window.innerWidth, window.innerHeight);
    renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));
    renderer.toneMapping = THREE.ACESFilmicToneMapping;
    renderer.toneMappingExposure = 1.25;
    container.appendChild(renderer.domElement);

    // Génération de la voûte céleste particulaire (Étoiles distantes)
    const starGeometry = new THREE.BufferGeometry();
    const starCount = 8000;
    const starPositions = new Float32Array(starCount * 3);
    for (let i = 0; i < starCount * 3; i += 3) {
        const radius = 6000 + Math.random() * 4000;
        const u = Math.random();
        const v = Math.random();
        const theta = u * 2.0 * Math.PI;
        const phi = Math.acos(2.0 * v - 1.0);
        starPositions[i] = radius * Math.sin(phi) * Math.cos(theta);
        starPositions[i+1] = radius * Math.sin(phi) * Math.sin(theta);
        starPositions[i+2] = radius * Math.cos(phi);
    }
    starGeometry.setAttribute('position', new THREE.BufferAttribute(starPositions, 3));
    const starMaterial = new THREE.PointsMaterial({ color: 0xffffff, size: 1.2, transparent: true, opacity: 0.9, sizeAttenuation: true });
    const starField = new THREE.Points(starGeometry, starMaterial);
    scene.add(starField);

    // Structure Éclairage Stellaire
    const ambientLight = new THREE.AmbientLight(0xffffff, 0.08);
    scene.add(ambientLight);

    // Point d'émission central (Le Soleil éclaire les objets de manière réaliste)
    const stellarFluxLight = new THREE.PointLight(0xffffff, 3.5, 0, 0);
    stellarFluxLight.position.set(0, 0, 0);
    scene.add(stellarFluxLight);

    // Contrôles orbitaux
    controls = new THREE.OrbitControls(camera, renderer.domElement);
    controls.enableDamping = true;
    controls.dampingFactor = 0.05;
    controls.maxDistance = 15000;
    controls.minDistance = 2;

    window.addEventListener('resize', onResizeAction, false);
    executeRenderLoop();
}

function onResizeAction() {
    camera.aspect = window.innerWidth / window.innerHeight;
    camera.updateProjectionMatrix();
    renderer.setSize(window.innerWidth, window.innerHeight);
}

function resetStructuralEnvironment() {
    Object.values(activeMeshes).forEach(m => scene.remove(m));
    Object.values(activeTraceLines).forEach(l => scene.remove(l));
    activeMeshes = {};
    activeTraceLines = {};
    domCameraSelect.innerHTML = '<option value="soleil">☀️ Baricentre (Soleil)</option>';
    totalMatrixSteps = 0;
    executionPointer = 0;
}

function injectSimulationMatrix(data) {
    resetStructuralEnvironment();
    jsonSimulationSet = data;

    const trackedBodies = Object.keys(jsonSimulationSet);
    domTelCount.textContent = trackedBodies.length;

    const standardSphere = new THREE.SphereGeometry(1, 32, 32);

    trackedBodies.forEach(bodyName => {
        const telemetryTrack = jsonSimulationSet[bodyName];
        totalMatrixSteps = Math.max(totalMatrixSteps, telemetryTrack.length);

        // Option d'ancrage caméra
        if (bodyName !== 'soleil') {
            const optionNode = document.createElement('option');
            optionNode.value = bodyName;
            optionNode.textContent = `🪐 ${bodyName.toUpperCase()}`;
            domCameraSelect.appendChild(optionNode);
        }

        const hexColor = GRAPHICS_CONFIG.colors[bodyName] || 0xffffff;
        const normalizedRadius = GRAPHICS_CONFIG.sizes[bodyName] || 0.4;

        let material;
        if (bodyName === 'soleil') {
            material = new THREE.MeshBasicMaterial({ color: hexColor });
        } else {
            material = new THREE.MeshStandardMaterial({
                color: hexColor,
                roughness: 0.3,
                metalness: 0.2,
                bumpScale: 0.05
            });
        }

        const mesh = new THREE.Mesh(standardSphere, material);
        mesh.scale.set(normalizedRadius, normalizedRadius, normalizedRadius);
        scene.add(mesh);
        activeMeshes[bodyName] = mesh;

        // Construction géométrique des traces d'orbite précalculées
        const linePositions = new Float32Array(telemetryTrack.length * 3);
        for (let step = 0; step < telemetryTrack.length; step++) {
            const coordinates = telemetryTrack[step][0];
            linePositions[step * 3] = coordinates[0] / METRIC_SCALE;
            linePositions[step * 3 + 1] = coordinates[2] / METRIC_SCALE; // Inversion projective Y/Z standard
            linePositions[step * 3 + 2] = coordinates[1] / METRIC_SCALE;
        }

        const trajectoryGeometry = new THREE.BufferGeometry();
        trajectoryGeometry.setAttribute('position', new THREE.BufferAttribute(linePositions, 3));
        trajectoryGeometry.setDrawRange(0, 0); // Masque les lignes au point zéro

        const trajectoryMaterial = new THREE.LineBasicMaterial({
            color: hexColor,
            transparent: true,
            opacity: 0.25,
            blending: THREE.AdditiveBlending
        });

        const structuralLine = new THREE.Line(trajectoryGeometry, trajectoryMaterial);
        if (bodyName !== 'soleil') {
            scene.add(structuralLine);
            activeTraceLines[bodyName] = structuralLine;
        }
    });

    domTelSteps.textContent = totalMatrixSteps;
    domTimelineSlider.max = totalMatrixSteps - 1;
    
    // Activation globale de l'interface
    domBtnPlayback.disabled = false;
    domBtnReset.disabled = false;
    domSpeedSlider.disabled = false;
    domTimelineSlider.disabled = false;
    domCameraSelect.disabled = false;
    domChkOrorbits.disabled = false;

    syncPositionalVectors();
}

function syncPositionalVectors() {
    if (!jsonSimulationSet) return;

    const pointerInteger = Math.floor(executionPointer);
    const bodyKeys = Object.keys(jsonSimulationSet);

    bodyKeys.forEach(bodyName => {
        const track = jsonSimulationSet[bodyName];
        const mesh = activeMeshes[bodyName];
        
        const index = Math.min(pointerInteger, track.length - 1);
        const positionalNode = track[index][0];

        const x = positionalNode[0] / METRIC_SCALE;
        const y = positionalNode[2] / METRIC_SCALE;
        const z = positionalNode[1] / METRIC_SCALE;

        mesh.position.set(x, y, z);

        // Tracé progressif de l'orbite
        if (activeTraceLines[bodyName]) {
            activeTraceLines[bodyName].geometry.setDrawRange(0, index + 1);
        }
    });

    // Tracking cinématique de la cible de focalisation
    if (currentFocusTarget && activeMeshes[currentFocusTarget]) {
        const focalTargetPos = activeMeshes[currentFocusTarget].position;
        controls.target.copy(focalTargetPos);
    }

    // Rafraîchissement des modules télémétriques
    const totalElapsedSeconds = pointerInteger * 3600;
    const elapsedDays = totalElapsedSeconds / 86400;

    domTelDays.textContent = elapsedDays.toFixed(2) + " jours";
    domTimelineSlider.value = pointerInteger;
    domTimelinePct.textContent = Math.round((pointerInteger / (totalMatrixSteps - 1)) * 100) + "%";
}

function executeRenderLoop() {
    requestAnimationFrame(executeRenderLoop);

    if (engineIsRunning && jsonSimulationSet) {
        executionPointer += structuralSpeedMultiplier;
        if (executionPointer >= totalMatrixSteps) {
            executionPointer = 0; // Boucle de lecture infinie
        }
        syncPositionalVectors();
    }

    controls.update();
    renderer.render(scene, camera);
}

// Configuration des Gestionnaires d'Événements UI
domFileInput.addEventListener('change', (e) => {
    const uploadedFile = e.target.files[0];
    if (!uploadedFile) return;

    domFileLabel.textContent = uploadedFile.name;
    domLoaderOverlay.style.display = 'flex';

    const filePipelineReader = new FileReader();
    filePipelineReader.onload = function(event) {
        try {
            // Nettoyage proactif des variables inf/nan potentielles générées par le C
            let cleanText = event.target.result.replace(/ (nan|inf|-inf|Infinity|-Infinity|NaN) /gi, "0.0");
            const parsedMatrix = JSON.parse(cleanText);
            injectSimulationMatrix(parsedMatrix);
            
            // Repositionnement initial optimal de la caméra d'observation
            camera.position.set(0, 800, 1500);
            controls.target.set(0, 0, 0);
            
            setTimeout(() => {
                domLoaderOverlay.style.display = 'none';
            }, 500);
        } catch (err) {
            console.error("Pipeline failure during file translation :", err);
            alert("Erreur de parsing JSON : " + err.message + "\nAssure-toi que la dernière planète de ton JSON n'a pas de virgule à la fin de son tableau.");
            domLoaderOverlay.style.display = 'none';
        }
    };
    filePipelineReader.readAsText(uploadedFile);
});

domBtnPlayback.addEventListener('click', () => {
    if (!jsonSimulationSet) return;
    engineIsRunning = !engineIsRunning;
    domBtnPlayback.textContent = engineIsRunning ? "Pause" : "Lecture";
    domBtnPlayback.className = engineIsRunning ? "" : "btn-primary";
});

domBtnReset.addEventListener('click', () => {
    executionPointer = 0;
    syncPositionalVectors();
});

domSpeedSlider.addEventListener('input', (e) => {
    structuralSpeedMultiplier = parseFloat(e.target.value);
    domSpeedVal.textContent = structuralSpeedMultiplier.toFixed(1).replace('.0', '') + "x";
});

domTimelineSlider.addEventListener('input', (e) => {
    executionPointer = parseInt(e.target.value);
    syncPositionalVectors();
});

domCameraSelect.addEventListener('change', (e) => {
    currentFocusTarget = e.target.value;
    if (activeMeshes[currentFocusTarget]) {
        const currentPos = activeMeshes[currentFocusTarget].position;
        if (currentFocusTarget === 'soleil') {
            camera.position.set(0, 1200, 2500); // Vue large pour le grand Soleil
        } else {
            // Calcul automatique de la distance selon la taille de la planète
            const targetSize = GRAPHICS_CONFIG.sizes[currentFocusTarget] || 1.0;
            const cameraOffset = targetSize * 4.5; 
            
            camera.position.set(
                currentPos.x, 
                currentPos.y + (cameraOffset * 0.4), 
                currentPos.z + cameraOffset
            );
        }
    }
});

domChkOrorbits.addEventListener('change', (e) => {
    const visibilityState = e.target.checked;
    Object.values(activeTraceLines).forEach(lineMesh => {
        lineMesh.visible = visibilityState;
    });
});

// Lancement natif de l'infrastructure
initGraphicsEngine();