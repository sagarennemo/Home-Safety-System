<template>
  <section class="alarm-control">
    <div class="alarm-header">
      <img class="icon" src="/img/alarm_bell.svg" alt="bell icon" />
      <h2>Alarm Control</h2>
    </div>

    <div v-if="props.dbSettings.is_armed">
      <div class="armed-box">
        ARMED
        <ul>
          <li v-for="sensor in settings.sensors" :key="sensor.name">
            <label :for="sensor.name">
              {{ sensor.name }}
              <input
                type="checkbox"
                :id="sensor.name"
                :checked="props.sensorStates[sensor.id]"
                @click.prevent="((pendingSensor = sensor), popUpMessage(), (isOpen = true))"
              />
            </label>
          </li>
        </ul>
      </div>
      <button class="btn-disarm" @click="(popUpMessage(), (isOpen = true))">DISARM</button>
    </div>

    <div v-else>
      <button class="btn-arm" @click="(popUpMessage(), (isOpen = true))">ARM</button>
      <div class="disarmed-box">
        <p id="disarmed">DISARMED</p>
        <ul>
          <li>Green LED ON</li>
          <li>Motion Sensor OFF</li>
          <li>Loudness Sensor OFF</li>
          <li>Flame Sensor OFF</li>
          <li>Sound Sensor OFF</li>
        </ul>
      </div>
    </div>
  </section>

  <teleport to="body">
    <div class="modal-bg" v-if="isOpen">
      <div class="modal">
        <p>{{ modal_message }}</p>
        <form @submit.prevent="confirm">
          <input
            id="pin"
            v-model="pinInput"
            type="password"
            class="input-field"
            placeholder="Enter Your Pin"
            maxlength="4"
            inputmode="numeric"
            required
          />
          <p v-if="errorMessage" class="error-message">{{ errorMessage }}</p>
          <div class="modal-buttons">
            <button type="submit">Confirm</button>
            <button
              type="button"
              @click="
                ((isOpen = false), (errorMessage = ''), (pinInput = ''), (pendingSensor = null))
              "
            >
              Cancel
            </button>
          </div>
        </form>
      </div>
    </div>
  </teleport>
</template>

<script setup>
import { ref, computed, watch } from 'vue'
import { useSettingsStore } from '@/stores/settings'
import { useAuthStore } from '@/stores/auth'

const props = defineProps({
  sensorData: Object,
  sensorStates: Object,
  dbSettings: Object,
})

const emit = defineEmits(['alarm-triggered', 'mqtt-publish', 'sensor-toggled', 'armed-changed'])

const settings = useSettingsStore()
const auth = useAuthStore()

const isOpen = ref(false)
const pendingSensor = ref(null)
const modal_message = ref('')
const pinInput = ref('')
const errorMessage = ref('')

const API = 'http://localhost:3000'

function popUpMessage() {
  if (pendingSensor.value) {
    modal_message.value = `Enter your pin to ${
      props.sensorStates[pendingSensor.value.id] ? 'deactivate' : 'activate'
    } the ${pendingSensor.value.name}`
  } else {
    modal_message.value = `Enter your pin to ${props.dbSettings.is_armed ? 'disarm' : 'arm'} the system`
  }
}

async function confirm() {
  try {
    const response = await fetch(`${API}/verify-pin`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: auth.username, pin: pinInput.value }),
    })

    const data = await response.json()

    if (response.ok) {
      try {
        if (pendingSensor.value) {
          const newState = !props.sensorStates[pendingSensor.value.id]
          await fetch(`${API}/sensors/${auth.householdId}/${pendingSensor.value.id}`, {
            method: 'PATCH',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ enabled: newState }),
          })
          emit('sensor-toggled', { id: pendingSensor.value.id, enabled: newState })
          await fetch(`${API}/events/${auth.householdId}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
              type: 'sensorState',
              sensor: 'Sensor State',
              message: `${pendingSensor.value.name} was ${newState ? 'activated' : 'deactivated'}`,
            }),
          })
          // publish this over MQTT
          emit('mqtt-publish', {
            topic: `home/vue/${pendingSensor.value.id}`,
            message: newState ? 'on' : 'off',
            options: { retain: true, qos: 1 },
          })
          pendingSensor.value = null
        } else {
          await fetch(`${API}/settings/${auth.householdId}/armed`, {
            method: 'PATCH',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ is_armed: !props.dbSettings.is_armed }),
          })
          await fetch(`${API}/events/${auth.householdId}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
              type: 'systemState',
              sensor: 'System State',
              message: !props.dbSettings.is_armed
                ? 'The system was armed'
                : 'The system was disarmed',
            }),
          })
          emit('mqtt-publish', {
            topic: 'home/vue/commands',
            message: !props.dbSettings.is_armed ? 'armed' : 'disarmed',
            options: { retain: true, qos: 1 },
          })
          emit('armed-changed', !props.dbSettings.is_armed)
        }
      } catch (err) {
        console.error('Failed to save action:', err)
      }

      isOpen.value = false
      pinInput.value = ''
      errorMessage.value = ''
    } else {
      errorMessage.value = data.error
      pinInput.value = ''
    }
  } catch (err) {
    console.error('Verification error:', err)
    errorMessage.value = 'Something went wrong'
  }
}

// Alarm logic
const isSensorEnabled = (id) => props.sensorStates[id]

const isAlarmTriggered = computed(() => {
  if (!props.dbSettings?.is_armed) return []

  const alarms = []

  if (isSensorEnabled('temp_and_hum')) {
    if (props.sensorData.temperature > props.dbSettings.max_temp) alarms.push('heat')
    if (props.sensorData.temperature < props.dbSettings.min_temp) alarms.push('cold')
    if (props.sensorData.humidity > props.dbSettings.max_hum) alarms.push('wet')
    if (props.sensorData.humidity < props.dbSettings.min_hum) alarms.push('dry')
  }
  if (isSensorEnabled('motion') && props.sensorData.motion === 'Detected') alarms.push('motion')
  if (isSensorEnabled('sound') && props.sensorData.loudness > props.dbSettings.max_noise)
    alarms.push('sound')
  if (isSensorEnabled('flame') && props.sensorData.flame === 'Detected') alarms.push('flame')

  return alarms
})

const previousAlarms = ref([])

watch(
  isAlarmTriggered,
  (newAlarms) => {
    previousAlarms.value = [...newAlarms]
    emit('alarm-triggered', newAlarms)
  },
  { deep: true },
)
</script>

<style scoped>
/*ALARM Section*/

.alarm-control {
  width: 100%;
  max-width: 900px;
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 20px;
  border-radius: 10px;
  margin-top: 15px;
}

.alarm-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

.icon {
  width: 28px;
  height: 28px;
}

.alarm-status {
  margin-top: 15px;
  display: flex;
  justify-content: space-between;
  align-items: flex-start;
}

.armed-box {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50);
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 8px;
  width: 40%;
  margin-bottom: 15px;
}

.btn-disarm {
  background: linear-gradient(to right, #d0f0bf, #a8e6cf, #74b49a);
  color: white;
  font-weight: bold;
  font-size: 20px;
  padding: 12px 50px;
  border: white solid;
  border-radius: 10px;
  cursor: pointer;
}

.btn-arm {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50);
  color: white;
  font-weight: bold;
  font-size: 20px;
  padding: 12px 50px;
  border: white solid;
  border-radius: 10px;
  cursor: pointer;
}
.disarmed-box {
  background: linear-gradient(to right, #d0f0bf, #a8e6cf, #74b49a);
  color: black;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 8px;
  width: 40%;
  margin-top: 15px;
}

.armed {
  color: #444;
}
</style>
