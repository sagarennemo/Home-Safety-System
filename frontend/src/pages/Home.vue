<template>
  <main class="home">
    <!--Top Nav Bar-->
    <nav class="topnav">
      <router-link to="/settings">
        <img class="settings" src="/img/settings.png" alt="Settings icon" />
      </router-link>
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Safety System Logo" />
    </nav>

    <!--Header-->
    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>

    <!--MQTT AND SENSOR ERRORS-->
    <div v-if="mqttError" class="error-banner error-banner--critical">
      {{ mqttError }}
    </div>
    <div v-if="sensorError" class="error-banner">
      {{ sensorError }}
    </div>

    <!--Alarm Control Section-->
    <section class="alarm-control">
      <div class="alarm-header">
        <img class="icon" src="/img/alarm_bell.svg" alt="bell icon" />
        <h2>Alarm Control</h2>
      </div>
      <!--Button needed here, for later arming/disarming-->
      <div v-if="settings.isArmed">
        <div class="armed-box">
          ARMED
          <ul>
            <li v-for="sensor in settings.sensors" :key="sensor.name">
              <label for="sensor.name"
                >{{ sensor.name }}
                <input
                  type="checkbox"
                  :id="sensor.name"
                  :checked="sensor.enabled"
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

    <!--First row of sensors-->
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

    <!--Second row of sensors-->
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

    <section class="activity">
      <div class=""></div>
      <h3>Activity</h3>
      <div v-for="log in settings.activity" :key="log.time" class="activity-log">
        <p>{{ log.message }}</p>
        <p>{{ log.time }}</p>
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
  </main>
</template>

<script setup>
import { useSettingsStore } from '@/stores/settings'
import { useAuthStore } from '@/stores/auth'
import { ref, onMounted, computed, watch, onUnmounted } from 'vue'
import mqtt from 'mqtt'

const settings = useSettingsStore()
const auth = useAuthStore()
const isOpen = ref(false)
const pendingSensor = ref(null)
const modal_message = ref('')
const pinInput = ref('')
const errorMessage = ref('')

function popUpMessage() {
  if (pendingSensor.value) {
    modal_message.value = `Enter your pin to ${
      pendingSensor.value.enabled ? 'deactivate' : 'activate'
    } the ${pendingSensor.value.name}`
  } else {
    modal_message.value = `Enter your pin to ${settings.isArmed ? 'disarm' : 'arm'} the system`
  }
}

function confirm() {
  if (pinInput.value === auth.pin) {
    if (pendingSensor.value) {
      pendingSensor.value.enabled = !pendingSensor.value.enabled
      settings.addActivity(
        `${pendingSensor.value.name} was ${
          pendingSensor.value.enabled ? 'activated' : 'deactivated'
        }`,
      )
      if (client) {
        client.publish(
          `home/vue/${pendingSensor.value.id}`,
          pendingSensor.value.enabled ? 'on' : 'off',
          { retain: true, qos: 1 },
        )
      }
      pendingSensor.value = null
    } else {
      settings.changeState()
      if (client) {
        client.publish(`home/vue/commands`, settings.isArmed ? 'armed' : 'disarmed', {
          retain: true,
          qos: 1,
        })
      }
    }
    isOpen.value = false
    pinInput.value = ''
    errorMessage.value = ''
  } else {
    errorMessage.value = 'Incorrect pin'
    pinInput.value = ''
  }
}
// Live sensor data from Wio Terminal---------------------------------
const sensorData = ref({
  loudness: '--',
  motion: '--',
  temperature: '--',
  humidity: '--',
  flame: '--',
})
//MQTT connection check and state--------------------------------------------------------------
const mqttStatus = ref('Connecting...')

const mqttError = computed(() => {
  if (mqttStatus.value == 'Connected') return null
  if (mqttStatus.value == 'Connecting...') return null //cause not an error yet
  return `MQTT connection lost - status: ${mqttStatus.value}. Live data is not available currently.`
})

const STALE_THRESHOLD = 2 * 60 * 1000 //becomes stale if there is no message for 2 mins
const lastMessageAt = ref(null) //keeping a timestamp here of the last received message
const now = ref(Date.now())
let timer = null //in order to update "now" every second

const sensorStale = computed(() => {
  if (!lastMessageAt.value) return false
  return now.value - lastMessageAt.value > STALE_THRESHOLD
})
//checks whether the sensor value displayed is --
const missingFields = computed(() =>
  Object.keys(sensorData.value).filter((k) => sensorData.value[k] === '--'),
)

//Sensor error message-----------------------------------------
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

onMounted(() => {
  nowTimer = setInterval(() => {
    now.value = Date.now()
  }, 1000)

  inactivityTimer = setInterval(() => {
    const now = Date.now()

    // Hour input * milliseconcs
    isInactive.value.temperature = now - lastChange.temperature.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000) 

    isInactive.value.humidity = now - lastChange.humidity.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000)

    isInactive.value.loudness = now - lastChange.loudness.value > settings.INACTIVE_LIMIT * (60 * 60 * 1000)
  }, 1000)
})

onUnmounted(() => {
  clearInterval(nowTimer)
  clearInterval(inactivityTimer)

  if (client) client.end(true)
})
//MQTT setup-----------------------------------------------------------------------
let client = null

onMounted(() => {
  // WebSockets port 8000 — browsers can't use TCP port 1883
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
      const sensorId = topic.split('/').pop() // gets 'motion', 'flame' etc.
      const sensor = settings.sensors.find((s) => s.id === sensorId)
      if (sensor) {
        sensor.enabled = message.toString() === 'on'
      }
      return
    }
    try {
      const data = JSON.parse(message.toString())

      if (data.loudness !== previousValues.loudness) {
      previousValues.loudness = data.loudness
      lastChange.loudness.value = Date.now()
      }

      sensorData.value.loudness = data.loudness

      const motionValue =
        data.motion === 'disabled' ? 'Disabled' : data.motion === 1 ? 'Detected' : 'Clear'

      sensorData.value.motion = motionValue

      const temp =
        data.temperature === 'disabled' ? 'Disabled' : data.temperature.toFixed(1) + ' °C'
      if (temp !== previousValues.temperature) {
      previousValues.temperature = temp
      lastChange.temperature.value = Date.now()
    }
      sensorData.value.temperature = temp

      const hum = data.humidity === 'disabled' ? 'Disabled' : data.humidity.toFixed(1) + ' %'
      if (hum !== previousValues.humidity) {
      previousValues.humidity = hum
      lastChange.humidity.value = Date.now()
      }
      sensorData.value.humidity = hum

      const flameValue =
        data.flame === 'disabled' ? 'Disabled' : data.flame === 1 ? 'Detected' : 'Clear'

      sensorData.value.flame = flameValue

      lastMessageAt.value = now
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

//Alarm logic----------------------------------------------------------

const isSensorEnabled = (id) => settings.sensors.find((s) => s.id === id)?.enabled

const isAlarmTriggered = computed(() => {
  if (!settings.isArmed) return []

  const alarms = []

  if (isSensorEnabled('temp_and_hum')) {
    if (sensorData.value.temperature > settings.maxTemp) alarms.push('heat')

    if (sensorData.value.temperature < settings.minTemp) alarms.push('cold')

    if (sensorData.value.humidity > settings.maxHum) alarms.push('wet')

    if (sensorData.value.humidity < settings.minHum) alarms.push('dry')
  }

  if (isSensorEnabled('motion') && sensorData.value.motion == 'Detected') alarms.push('motion')

  if (isSensorEnabled('sound') && sensorData.value.loudness > settings.maxNoise)
    alarms.push('sound')

  if (isSensorEnabled('flame') && sensorData.value.flame == 'Detected') alarms.push('flame')

  return alarms
})

const previousAlarms = ref([])

watch(
  isAlarmTriggered,
  (newAlarms) => {
    const added = newAlarms.filter((trigger) => !previousAlarms.value.includes(trigger))

    added.forEach((type) => {
      settings.triggerAlarm(type)
    })

    previousAlarms.value = [...newAlarms]
  },

  { deep: true },
)
</script>

<style>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.home {
  font-family: 'Roboto', sans-serif;
}
</style>
<style scoped>
/*LAYOUT*/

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

/**ERROR BANNERS FOR MQTT AND SENSORS */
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

/*SENSOR DATA Rows*/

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

/*ACTIVITY Section*/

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

.activity h3 {
  margin-bottom: 10px;
  color: #333;
}

.activity-log {
  display: flex;
  width: 100%;
  justify-content: space-between;
  color: #333;
  font-weight: 370;
  border-bottom: 0.5px solid #a8a3a3;
}

/* Pop up for arming/disarming */
.modal-bg {
  position: fixed;
  top: 0;
  left: 0;
  width: 100vw;
  height: 100vh;
  background-color: rgba(0, 0, 0, 0.5);
  display: flex;
  justify-content: center;
  align-items: center;
}

.modal {
  position: relative;
  background-color: #eeeeee;
  padding: 50px 100px;
  border-radius: 8px;
  box-shadow: 0px 5px 15px 1px rgba(0, 0, 0, 0.5);
  display: flex;
  flex-direction: column;
  align-items: center;
  gap: 10px;
}

.modal input {
  height: 48px;
  padding-inline: 14px;
  border: none;
  border-radius: 15px;
  width: 100%;
  outline: none;
  cursor: text;
}

.modal-buttons {
  display: flex;
  justify-content: center;
  gap: 15px;
}
.modal button[type='submit'] {
  background: #054650;
  color: white;
  padding: 10px 30px;
  border: none;
  border-radius: 8px;
  cursor: pointer;
  margin-top: 10px;
}

.modal button[type='button'] {
  background: #ccc;
  color: #333;
  padding: 10px 30px;
  border: none;
  border-radius: 8px;
  cursor: pointer;
  margin-top: 10px;
}

.error-message {
  color: #ff7f50;
  font-size: 14px;
  text-align: center;
}
</style>
