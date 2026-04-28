<template>
  <main class="home">
    <!--Top Nav Bar-->
    <nav class="topnav">
      <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Safety System Logo" />
    </nav>

    <!--Header-->
    <header class="header">
      <h2 id="MyHome-text">My <b>Home</b></h2>
    </header>

    <!--Alarm Control Section-->
    <section class="alarm-control">
      <div class="alarm-header">
        <img class="icon" src="/img/alarm_bell.svg" alt="bell icon" />
        <h2>Alarm Control</h2>
      </div>
      <!--Button needed here, for later arming/disarming-->
      <div v-if="isArmed">
        <div class="armed-box">
          ARMED
          <ul>
            <div v-for="sensor in sensors" :key="sensor.name">
              <li>
                <label for="sensor.name"
                  >{{ sensor.name }}
                  <input type="checkbox" :id="sensor.name" v-model="sensor.enabled" />
                </label>
              </li>
            </div>
          </ul>
        </div>
        <button class="btn-disarm" @click="changeState">DISARM</button>
      </div>
      <div v-else>
        <button class="btn-arm" @click="changeState">ARM</button>
        <div class="disarmed-box">
          <p id="disarmed">DISARMED</p>
          <ul>
            <li>Green LED ON</li>
            <li>Motion Sensor OFF</li>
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
      </div>

      <div class="box" :class="{ sound: isAlarmTriggered.includes('sound') }">
        <div class="box-header">
          <img class="icon" src="/img/lock.svg" />
          <h3>Sound</h3>
        </div>
      </div>


      <div class="box" :class="{ flame: isAlarmTriggered.includes('flame') }">
        <div class="box-header">
          <img class="icon" src="/img/carbon_smoke.svg" />
          <h3>Flame Detection</h3>
        </div>
      </div>
    </div>

    <!--Second row of sensors-->
    <div class="sensors-row">
      <div class="box" :class="{ 
        heat: isAlarmTriggered.includes('heat'), 
        cold: isAlarmTriggered.includes('cold') }">
        <div class="box-header">
          <img class="icon" src="/img/temp_icon.svg" />
          <h3>Temperature</h3> 
        </div>
      </div>

      <div class="box" :class="{ 
        dry: isAlarmTriggered.includes('dry'), 
        wet: isAlarmTriggered.includes('wet') }">
        <div class="box-header">
          <img class="icon" src="/img/humidity_icon.svg" />
          <h3>Humidity</h3>
        </div>
      </div>
    </div>

    <section class="activity">
      <h3>Activity</h3>
      <!-- EMPTY container, can add real time values later -->
    </section>
  </main>
</template>

<script setup>
import { ref, computed, onMounted } from 'vue'

const isArmed = ref(true)
const sensors = ref([
  { id: 'motion', name: 'Motion detector', enabled: true },
  { id: 'flame', name: 'Flame sensor', enabled: true },
  { id: 'sound', name: 'Sound sensor', enabled: true },
  { id: 'temp and hum', name: 'Temperature and Humidity sensor', enabled: true },
])

function changeState() {
  isArmed.value = !isArmed.value
}

const temperature = ref(false)
const humidity = ref(false)
const motion = ref(false)
const flame = ref(false)
const sound = ref(false)

const isSensorEnabled = (id) => 
  sensors.value.find(s => s.id === id)?.enabled

const isAlarmTriggered = computed(() => {
  if (!isArmed.value) return []

  const alarms = []

  if (isSensorEnabled('temp and hum') && temperature.value > 40)
    alarms.push('heat')

  if (isSensorEnabled('temp and hum') && temperature.value < 10)
    alarms.push('cold')

  if (isSensorEnabled('temp and hum') && humidity.value > 60)
    alarms.push('wet')

  if (isSensorEnabled('temp and hum') && humidity.value < 10)
    alarms.push('dry')

  if (isSensorEnabled('motion') && motion.value > 0)
    alarms.push('motion')

  if (isSensorEnabled('sound') && sound.value > 800)
    alarms.push('sound')

  if (isSensorEnabled('flame') && flame.value > 0)
    alarms.push('flame')

  return alarms
})

// placeholder for actual input data, only used to simulate
// currently working on 10 sec intervals
onMounted(() => {
  setInterval(() => {
    temperature.value = Math.floor(Math.random() * 100)
    humidity.value = Math.floor(Math.random() * 101)
    motion.value = Math.floor(Math.random() * 2)
    flame.value = Math.floor(Math.random() * 2)
    sound.value = Math.floor(Math.random() * 1024) 
  }, 5000)
})

</script>

<style>
@import url('https://fonts.googleapis.com/css2?family=Roboto:ital,wght@0,100..900;1,100..900&display=swap');
.home {
  font-family: 'Roboto', sans-serif;
}

:root{
  --box-temp: #eeeeee;
  --box-hum: #eeeeee;
  --box-motion: #eeeeee;
  --box-flame: #eeeeee;
}

</style>
<style scoped>
/*LAYOUT*/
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
  justify-content: center;
  align-items: center;
  padding: 8px;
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
  width: 60%;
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
  width: 60%;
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
  background: #eeeeee
}

.heat {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.cold {
  background: linear-gradient(to right, #9ad8ee, #55c4e6, #3ab1ec), #eeeeee;
}

.dry {
  background: linear-gradient(to right, #ffd1a5, #ffb470, #ff7f50), #eeeeee;
}

.wet {
  background: linear-gradient(to right, #9ad8ee, #55c4e6, #3ab1ec), #eeeeee;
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
</style>
