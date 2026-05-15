<template>
  <div class="event-history">
    <div class="event-history__header">
      <h3>Event History</h3>
      <!-- AC 5.4.2: clear button, only shown when events exist -->
      <button v-if="events.length > 0" class="clear-btn" @click="clearEvents">Clear History</button>
    </div>

    <!-- AC 5.4.3: shown when no events exist -->
    <p v-if="events.length === 0" class="no-events">No events have been recorded yet.</p>

    <!-- AC 5.4.4: full event list, newest first -->
    <ul v-else class="event-list">
      <li v-for="event in events" :key="event.id" class="event-item" :class="event.type">
        <span class="event-sensor">{{ event.sensor }}</span>
        <span class="event-message">{{ event.message }}</span>
        <span class="event-time">{{ formatTime(event.triggered_at) }}</span>
      </li>
    </ul>
  </div>
</template>

<script setup>
import { ref, onMounted } from 'vue'

const API = 'http://localhost:3000'
const events = ref([])

// AC 5.4.4: load all events when page opens
async function fetchEvents() {
  try {
    const res = await fetch(`${API}/events`)
    events.value = await res.json()
  } catch (err) {
    console.error('Failed to fetch events:', err)
  }
}

// AC 5.4.2: delete all events from DB and clear the screen
async function clearEvents() {
  try {
    await fetch(`${API}/events`, { method: 'DELETE' })
    events.value = []
  } catch (err) {
    console.error('Failed to clear events:', err)
  }
}

function formatTime(iso) {
  return new Date(iso).toLocaleString()
}

onMounted(fetchEvents)
</script>

<script>
export default { props: ['activity'] }
</script>
<style scoped>
.event-history {
  width: 100%;
  max-width: 940px;
  margin-top: 30px;
}
.event-history__header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 10px;
}
.event-history__header h3 {
  font-size: 1.2rem;
  color: #484654;
}
.clear-btn {
  background: #842029;
  color: white;
  border: none;
  border-radius: 6px;
  padding: 6px 14px;
  cursor: pointer;
  font-size: 0.85rem;
}
.clear-btn:hover {
  background: #a52834;
}

.no-events {
  color: #888;
  font-style: italic;
}
.event-list {
  list-style: none;
  padding: 0;
  margin: 0;
  display: flex;
  flex-direction: column;
  gap: 8px;
}
.event-item {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 10px 14px;
  border-radius: 8px;
  background: #eeeeee;
  font-size: 0.9rem;
  border-left: 4px solid #ccc;
}
.event-item.motion {
  border-left-color: #ff7f50;
}
.event-item.flame {
  border-left-color: #cc0000;
}
.event-item.heat {
  border-left-color: #ffb470;
}
.event-item.cold {
  border-left-color: #3ab1ec;
}
.event-item.wet {
  border-left-color: #55c4e6;
}
.event-item.dry {
  border-left-color: #ffb470;
}
.event-item.sound {
  border-left-color: #a78bfa;
}

.event-sensor {
  font-weight: 600;
  min-width: 150px;
}
.event-message {
  flex: 1;
  padding: 0 12px;
  color: #555;
}
.event-time {
  color: #888;
  font-size: 0.8rem;
  white-space: nowrap;
}
</style>
<style scoped>
.activity {
  width: 100%;
  max-width: 900px;
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 20px;
  border-radius: 10px;
  margin-top: 25px;
  min-height: 150px;
}

.activity-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 15px;
}

.activity h3 {
  color: #333;
}

.activity-log {
  display: flex;
  width: 100%;
  justify-content: space-between;
  color: #333;
  font-weight: 370;
  border-bottom: 0.5px solid #a8a3a3;
  padding: 8px 0;
}

.empty-state {
  color: #666;
  text-align: center;
  padding: 20px 0;
}
</style>
