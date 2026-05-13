<template>
  <section class="activity">
    <div class="activity-header">
      <h3>Event History</h3>

      <!-- Future database controls can go here -->
    </div>

    <div v-if="activity.length === 0" class="empty-state">No activity recorded yet.</div>

    <div v-for="log in activity" :key="log.time" class="activity-log">
      <p>{{ log.message }}</p>
      <p>{{ log.time }}</p>
    </div>
  </section>
</template>

<script setup>
defineProps({
  activity: {
    type: Array,
    required: true,
  },
})
</script>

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
