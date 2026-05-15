<template>
  <main class="home">
    <nav class="topnav">
      <router-link to="/settings">
        <img class="settings" src="/img/settings.png" alt="Settings icon" />
      </router-link>
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Safety System Logo" />
    </nav>

    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>

    <div v-if="mqttError" class="error-banner error-banner--critical">
      {{ mqttError }}
    </div>
    <div v-if="sensorError" class="error-banner">
      {{ sensorError }}
    </div>

    <AlarmControl
      :sensorData="sensorData"
      @alarm-triggered="isAlarmTriggered = $event"
      @mqtt-publish="handleMqttPublish"
    />

    <div class="sensors-row">
      <div class="box" :class="{ motion: isAlarmTriggered.includes('motion') }">
        <div class="box-header">
          <img class="icon" src="/img/motion_detection.svg" />
          <h3>Motion Detection</h3>
        </div>
        <p>{{ sensorData.motion }}</p>
      </div>

      <div class="box" :class="{ sound: isAlarmTriggered.includes('sound') }">
        <div class="box-header">
          <img class="icon" src="/img/wave-sound.png" />
          <h3>Sound</h3>
        </div>
        <p>{{ sensorData.loudness }}</p>
        <p v-if="isInactive.loudness">
          Value has been stale for
          {{ Math.floor((now - lastChange.loudness.value) / (12 * 60 * 60 * 1000)) }} hours
        </p>
      </div>

      <div class="box" :class="{ flame: isAlarmTriggered.includes('flame') }">
        <div class="box-header">
          <img class="icon" src="/img/carbon_smoke.svg" />
          <h3>Flame Detection</h3>
        </div>
        <p>{{ sensorData.flame }}</p>
      </div>
    </div>

    <div class="sensors-row">
      <div
        class="box"
        :class="{
          heat: isAlarmTriggered.includes('heat'),
          cold: isAlarmTriggered.includes('cold'),
        }"
      >
        <div class="box-header">
          <img class="icon" src="/img/temp_icon.svg" />
          <h3>Temperature</h3>
        </div>
        <p :class="{ inactive: isInactive.temperature }">{{ sensorData.temperature }}</p>
        <p v-if="isInactive.temperature">
          Value has been stale for
          {{ Math.floor((now - lastChange.temperature.value) / (12 * 60 * 60 * 1000)) }} hours
        </p>
      </div>

      <div
        class="box"
        :class="{
          dry: isAlarmTriggered.includes('dry'),
          wet: isAlarmTriggered.includes('wet'),
        }"
      >
        <div class="box-header">
          <img class="icon" src="/img/humidity_icon.svg" />
          <h3>Humidity</h3>
        </div>
        <p :class="{ inactive: isInactive.humidity }">{{ sensorData.humidity }}</p>
        <p v-if="isInactive.humidity">
          Value has been stale for
          {{ Math.floor((now - lastChange.humidity.value) / (12 * 60 * 60 * 1000)) }} hours
        </p>
      </div>
    </div>

    <EventHistory :activity="settings.activity" />
  </main>
</template>

<script setup>
import { ref, computed, onMounted, onUnmounted } from 'vue'
import { useSettingsStore } from '@/stores/settings'
import mqtt from 'mqtt'
import AlarmControl from './components/AlarmControl.vue'
import EventHistory from './components/EventHistory.vue'

const settings = useSettingsStore()

const isAlarmTriggered = ref([])

const sensorData = ref({
  loudness: '--',
  motion: '--',
  temperature: '--',
  humidity: '--',
  flame: '--',
})

const mqttStatus = ref('Connecting...')

const mqttError = computed(() => {
  if (mqttStatus.value === 'Connected') return null
  if (mqttStatus.value === 'Connecting...') return null
  return `MQTT connection lost - status: ${mqttStatus.value}. Live data is not available currently.`
})

const STALE_THRESHOLD = 2 * 60 * 1000 //becomes stale if there is no message for 2 mins
const lastMessageAt = ref(null) //keeping a timestamp here of the last received message
const now = ref(Date.now())

const sensorStale = computed(() => {
  if (!lastMessageAt.value) return false
  return now.value - lastMessageAt.value > STALE_THRESHOLD
})

const missingFields = computed(() =>
  Object.keys(sensorData.value).filter((k) => sensorData.value[k] === '--'),
)

const sensorError = computed(() => {
  if (mqttError.value) return null
  if (missingFields.value.length > 0 && !lastMessageAt.value) {
    return `Waiting for sensor data... (${missingFields.value.join(', ')})`
  }
  if (sensorStale.value) {
    return `Sensor data has not updated for over ${STALE_THRESHOLD / 60000} mins.`
  }
  if (missingFields.value.length > 0) {
    return `Missing readings for: ${missingFields.value.join(', ')}.`
  }
  return null
})

const lastChange = {
  loudness: ref(Date.now()),
  temperature: ref(Date.now()),
  humidity: ref(Date.now()),
}

const previousValues = {
  temperature: null,
  humidity: null,
  loudness: null,
  motion: null,
}

const isInactive = ref({
  temperature: false,
  humidity: false,
  loudness: false,
})

let nowTimer = null
let inactivityTimer = null
let client = null

//Database event recording ----------------------------------------------------------------
const API = 'http://localhost:3000'

async function recordEvent(type, sensor, message) {
  if (!settings.isArmed) return // AC 5.4.1: only store when armed

  try {
    await fetch(`${API}/events`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ type, sensor, message }),
    })
  } catch (err) {
    console.error('Failed to record event:', err)
  }
}

function handleMqttPublish({ topic, message, options }) {
  if (client) client.publish(topic, message, options)
}

onMounted(() => {
  nowTimer = setInterval(() => {
    now.value = Date.now()
  }, 1000)

  inactivityTimer = setInterval(() => {
    const now = Date.now()

    // Hour input * milliseconcs
    isInactive.value.temperature =
      now - lastChange.temperature.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000)

    isInactive.value.humidity =
      now - lastChange.humidity.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000)

    isInactive.value.loudness =
      now - lastChange.loudness.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000)
  }, 1000)

  client = mqtt.connect('wss://broker.hivemq.com:8884/mqtt')

  client.on('connect', () => {
    mqttStatus.value = 'Connected'
    client.subscribe('home/wio/sensors')
    client.subscribe('home/wio/state')
    client.subscribe('home/wio/sensorstate/+')

    client.publish(`home/vue/commands`, settings.isArmed ? 'armed' : 'disarmed', {
      retain: true,
      qos: 1,
    })
    settings.sensors.forEach((sensor) => {
      client.publish(`home/vue/${sensor.id}`, sensor.enabled ? 'on' : 'off', {
        retain: true,
        qos: 1,
      })
    })
  })

  client.on('message', (topic, message) => {
    if (topic === 'home/wio/state') {
      settings.isArmed = message.toString() === 'armed'
      return
    }
    if (topic.startsWith('home/wio/sensorstate/')) {
      const sensorId = topic.split('/').pop()
      const sensor = settings.sensors.find((s) => s.id === sensorId)
      if (sensor) {
        sensor.enabled = message.toString() === 'on'
      }
      return
    }
    try {
      const raw = message.toString().replace(/:\s*nan/gi, ': null') // replace nan with null
      const data = JSON.parse(raw)
      // LOUDNESS
      if (data.loudness !== previousValues.loudness) {
        previousValues.loudness = data.loudness
        lastChange.loudness.value = Date.now()
      }

      sensorData.value.loudness = data.loudness

      if (data.loudness > settings.maxNoise) {
        // this threshold needs to be adjusted by Vera to match users needs
        recordEvent('sound', 'Sound', `Loudness detected: ${data.loudness}`)
      }

      // MOTION
      const motionValue = data.motion === 1 ? 'Detected' : 'Clear'
      sensorData.value.motion = motionValue
      if (data.motion === 1) {
        recordEvent('motion', 'Motion Detection', 'Motion was detected')
      }

      const temp =
        data.temperature === 'disabled' ? 'Disabled' : data.temperature.toFixed(1) + ' °C'
      if (temp !== previousValues.temperature) {
        previousValues.temperature = temp
        lastChange.temperature.value = Date.now()
      }
      sensorData.value.temperature = temp

      if (data.temperature !== null && data.temperature !== 'disabled') {
        if (data.temperature > settings.maxTemp)
          recordEvent('heat', 'Temperature', `High temperature: ${temp}`)
        if (data.temperature < settings.minTemp)
          recordEvent('cold', 'Temperature', `Low temperature: ${temp}`)
      }

      const hum = data.humidity === 'disabled' ? 'Disabled' : data.humidity.toFixed(1) + ' %'
      if (hum !== previousValues.humidity) {
        previousValues.humidity = hum
        lastChange.humidity.value = Date.now()
      }
      sensorData.value.humidity = hum

      if (data.humidity !== null && data.humidity !== 'disabled') {
        if (data.humidity > settings.maxHum) recordEvent('wet', 'Humidity', `High humidity: ${hum}`)
        if (data.humidity < settings.minHum) recordEvent('dry', 'Humidity', `Low humidity: ${hum}`)
      }
      // FLAME
      const flameValue = data.flame === 1 ? 'Detected' : 'Clear'
      sensorData.value.flame = flameValue
      if (data.flame === 1) {
        recordEvent('flame', 'Flame Detection', 'Flame was detected')
      }
      lastMessageAt.value = now.value
    } catch (error) {
      console.error('Bad MQTT message:', error)
    }
  })

  client.on('error', (err) => {
    mqttStatus.value = 'Error: ' + err.message
  })

  client.on('offline', () => {
    mqttStatus.value = 'Disconnected'
  })

  client.on('reconnect', () => {
    mqttStatus.value = 'Reconnecting...'
  })
})

onUnmounted(() => {
  clearInterval(nowTimer)
  clearInterval(inactivityTimer)
  if (client) client.end(true)
})
</script>

<style>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.home {
  font-family: 'Roboto', sans-serif;
}
</style>
<style scoped>
.settings {
  height: 37px;
  width: 37px;
}

.home {
  color: #484654;
  width: 100%;
  min-height: 100vh;
  background: #ffffff;
  padding-bottom: 40px;
  padding-top: 70px;
  display: flex;
  flex-direction: column;
  align-items: center;
}

.topnav {
  width: 100%;
  background: #054650;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 8px 16px;
  position: fixed;
  top: 0;
  left: 0;
  height: 40px;
  z-index: 1000;
}

.topnav h1 {
  font-size: 20px;
  font-weight: 500;
}

.logo {
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
  width: 250px;
  height: auto;
}

.header {
  width: 100%;
  max-width: 900px;
  margin-top: 20px;
}

.myhome-title {
  font-size: 26px;
  color: #333;
}

.error-banner {
  background-color: #fff3cd;
  color: #856404;
  border: 1px solid #ffc107;
  border-radius: 6px;
  padding: 10px 14px;
  margin-bottom: 12px;
  font-size: 0.9rem;
}

.error-banner--critical {
  background-color: #f8d7da;
  color: #842029;
  border-color: #f5c2c7;
}

.sensors-row {
  width: 100%;
  max-width: 940px;
  display: flex;
  gap: 20px;
  margin-top: 20px;
}

.box,
.box-second {
  flex: 1;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 10px;
  align-content: center;
  background: #eeeeee;
}

.heat {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.cold {
  background: linear-gradient(to right, #9ad8ee, #55c4e6, #3ab1ec), #eeeeee;
}

.wet {
  background: linear-gradient(to right, #9ad8ee, #55c4e6, #3ab1ec), #eeeeee;
}

.dry {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.motion {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.flame {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.sound {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.box-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

.icon {
  width: 28px;
  height: 28px;
}
</style>
