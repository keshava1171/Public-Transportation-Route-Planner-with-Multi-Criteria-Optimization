// In-memory station and route data
const transportData = {
    stations: {},  // We'll add stations by clicking on the map
    routes: []
};

// Track selected points
let startPoint = null;
let endPoint = null;
let startMarker = null;
let endMarker = null;

// Map instance and layers
let map = null;
let routeLayer = null;
let markersLayer = null;

// Helper function to get line color
function getLineColor(line) {
    const colors = {
        'Red': '#e74c3c',
        'Blue': '#3498db',
        'Green': '#2ecc71',
        'B-42': '#e67e22',
        'B-12': '#9b59b6',
        'B-15': '#e74c3c',
        'B-22': '#3498db',
        'B-30': '#2ecc71',
        'T1': '#1abc9c',
        'T2': '#f1c40f',
        'X1': '#e74c3c',
        'default': '#7f8c8d'
    };
    return colors[line] || colors['default'];
}

// Initialize map
function initMap() {
    if (map) {
        map.remove();
    }
    routeLayer = L.layerGroup();
    markersLayer = L.layerGroup();
    // Set initial view to center of India
    map = L.map('map', { layers: [routeLayer, markersLayer] }).setView([20.5937, 78.9629], 5);
    
    // Add click event to set points
    map.on('click', function(e) {
        const latlng = e.latlng;
        
        // If no start point set, or both points are set, set start point
        if (!startPoint || (startPoint && endPoint)) {
            // Clear existing points if both are set
            if (startPoint && endPoint) {
                markersLayer.clearLayers();
                startPoint = null;
                endPoint = null;
                document.getElementById('start').value = '';
                document.getElementById('end').value = '';
            }
            
            // Set start point
            startPoint = { lat: latlng.lat, lng: latlng.lng };
            startMarker = L.marker([latlng.lat, latlng.lng], {
                icon: L.divIcon({ 
                    className: 'station-marker start', 
                    html: 'S',
                    iconSize: [30, 30]
                })
            }).addTo(markersLayer);
            
            // Update input field
            document.getElementById('start').value = `Custom Point (${latlng.lat.toFixed(4)}, ${latlng.lng.toFixed(4)})`;
        } 
        // If start point is set but no end point, set end point
        else if (!endPoint) {
            endPoint = { lat: latlng.lat, lng: latlng.lng };
            endMarker = L.marker([latlng.lat, latlng.lng], {
                icon: L.divIcon({ 
                    className: 'station-marker end', 
                    html: 'E',
                    iconSize: [30, 30]
                })
            }).addTo(markersLayer);
            
            // Update input field
            document.getElementById('end').value = `Custom Point (${latlng.lat.toFixed(4)}, ${latlng.lng.toFixed(4)})`;
            
            // Fit map to show both points
            if (startPoint && endPoint) {
                const bounds = L.latLngBounds([
                    [startPoint.lat, startPoint.lng],
                    [endPoint.lat, endPoint.lng]
                ]);
                map.fitBounds(bounds.pad(0.5));
            }
        }
    });
    
    // Add base map
    L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
        attribution: ' OpenStreetMap contributors',
        maxZoom: 19
    }).addTo(map);
    
    // Add a scale control
    L.control.scale().addTo(map);
    
    // Add a message to guide the user
    const info = L.control();
    info.onAdd = function() {
        this._div = L.DomUtil.create('div', 'info');
        this.update();
        return this._div;
    };
    info.update = function() {
        this._div.innerHTML = '<h4>Click on the map to set points</h4>' +
            (startPoint ? ' Start point set' : '') + 
            (endPoint ? '<br> End point set' : '');
    };
    info.addTo(map);
}

// Function to find the route
function findRoute() {
    if (!startPoint || !endPoint) {
        alert('Please set both start and end points by clicking on the map');
        return;
    }

    // Clear previous results
    document.getElementById('routeDetails').innerHTML = '';
    routeLayer.clearLayers();
    
    // Calculate distance in kilometers
    const distance = calculateDistance(startPoint.lat, startPoint.lng, endPoint.lat, endPoint.lng);
    const distanceKm = (distance / 1000).toFixed(2);
    
    // Estimate time (assuming average speed of 30 km/h for road travel)
    const avgSpeed = 30; // km/h
    const timeHours = distanceKm / avgSpeed;
    const hours = Math.floor(timeHours);
    const minutes = Math.round((timeHours - hours) * 60);
    
    // Estimate cost (10 INR per km as a rough estimate)
    const cost = Math.round(distanceKm * 10);
    
    // Create a polyline between the points
    const route = L.polyline(
        [
            [startPoint.lat, startPoint.lng],
            [endPoint.lat, endPoint.lng]
        ],
        {
            color: '#3388ff',
            weight: 6,
            opacity: 0.8,
            lineJoin: 'round'
        }
    ).addTo(routeLayer);
    
    // Add start and end markers with popups
    const startMarker = L.marker([startPoint.lat, startPoint.lng], {
        icon: L.divIcon({ 
            className: 'station-marker start', 
            html: 'S',
            iconSize: [30, 30]
        })
    }).addTo(routeLayer);
    
    const endMarker = L.marker([endPoint.lat, endPoint.lng], {
        icon: L.divIcon({ 
            className: 'station-marker end', 
            html: 'E',
            iconSize: [30, 30]
        })
    }).addTo(routeLayer);
    
    // Add popups
    startMarker.bindPopup('<b>Start Point</b>').openPopup();
    endMarker.bindPopup('<b>End Point</b>');
    
    // Display route info
    document.getElementById('routeDetails').innerHTML = `
        <div class="route-summary" style="padding: 15px; background: #f8f9fa; border-radius: 8px; margin-top: 15px;">
            <h3 style="margin-top: 0; color: #2c3e50;">Route Information</h3>
            <p><strong>Distance:</strong> ${distanceKm} km</p>
            <p><strong>Estimated Travel Time:</strong> ${hours > 0 ? hours + 'h ' : ''}${minutes}m</p>
            <p><strong>Estimated Cost:</strong> ₹${cost}</p>
            <p><small>Note: This is a straight-line distance. Actual travel distance and time may vary based on the route.</small></p>
        </div>
    `;
    
    // Fit the map to show the entire route
    const bounds = L.latLngBounds([
        [startPoint.lat, startPoint.lng],
        [endPoint.lat, endPoint.lng]
    ]);
    map.fitBounds(bounds.pad(0.2));
}

// Helper function to calculate distance between two points in meters using Haversine formula
function calculateDistance(lat1, lon1, lat2, lon2) {
    const R = 6371e3; // Earth's radius in meters
    const φ1 = lat1 * Math.PI / 180; // φ, λ in radians
    const φ2 = lat2 * Math.PI / 180;
    const Δφ = (lat2 - lat1) * Math.PI / 180;
    const Δλ = (lon2 - lon1) * Math.PI / 180;

    // Check if points are the same
    if (lat1 === lat2 && lon1 === lon2) {
        return 0; // Distance is 0 for same points
    }
    
    // Haversine formula
    const a = Math.sin(Δφ/2) * Math.sin(Δφ/2) +
              Math.cos(φ1) * Math.cos(φ2) *
              Math.sin(Δλ/2) * Math.sin(Δλ/2);
    const c = 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1-a));
    const distance = R * c; // in meters
    
    return distance;
}

// Function to show station suggestions
function showStationSuggestions(input) {
    // Implementation for showing station suggestions
    console.log('Showing suggestions for:', input.value);
}

// Wait for the DOM to be fully loaded
document.addEventListener('DOMContentLoaded', function() {
    // Initialize the map
    initMap();
    
    // Set up event listeners
    const findRouteBtn = document.getElementById('findRoute');
    if (findRouteBtn) {
        findRouteBtn.addEventListener('click', findRoute);
    }
    
    // Add input event listeners for station suggestions
    const startInput = document.getElementById('start');
    const endInput = document.getElementById('end');
    
    if (startInput) {
        startInput.addEventListener('input', function() {
            showStationSuggestions(this);
        });
    }
    
    if (endInput) {
        endInput.addEventListener('input', function() {
            showStationSuggestions(this);
        });
    }
});
