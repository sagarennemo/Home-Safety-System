<template>
  <div class="event-history">
    <div class="event-history__header">
      <h3>Event History</h3>
      <!-- clear button, only shown when events exist -->
      <button v-if="events.length > 0" class="clear-btn" @click="clearEvents">Clear History</button>
    </div>

    <!-- shown when no events exist -->
    <p v-if="events.length === 0" class="no-events">No events have been recorded yet.</p>

    <!--full event list, newest first -->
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
import { useAuthStore } from '@/stores/auth'
import { ref, onMounted, onUnmounted } from 'vue'

defineProps(['activity'])
const API = 'http://localhost:3000'
const events = ref([])
const auth = useAuthStore()

let poller = null

async function fetchEvents() {
  try {
    const res = await fetch(`${API}/events/${auth.householdId}`)
    events.value = await res.json()
  } catch (err) {
    console.error('Failed to fetch events:', err)
  }
}

//deleting all events on click
async function clearEvents() {
  try {
    await fetch(`${API}/events/${auth.householdId}`, { method: 'DELETE' })
    events.value = []
  } catch (err) {
    console.error('Failed to clear events:', err)
  }
}

function formatTime(iso) {
  return new Date(iso).toLocaleString()
}

onMounted(() => {
  fetchEvents()
  poller = setInterval(fetchEvents, 5000) //to refresh every 5 seconds
})

onUnmounted(() => {
  clearInterval(poller)
})
</script>

<style scoped>
.event-history {
  width: 100%;
  max-width: 900px;
  margin-top: 30px;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  border-radius: 10px;
  background: #eeeeee;
  padding: 15px;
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
  background: #ffffff;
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
