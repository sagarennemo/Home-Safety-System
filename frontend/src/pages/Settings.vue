<template>
  <main class="home">
    <nav class="topnav">
      <router-link to="/home">
        <img class="settings" src="/img/home.svg" />
      </router-link>
      <img class="logo" src="/img/HomeSafetyLogo.svg" />
    </nav>

    <div class="setting-box">
      <h2>Settings</h2>
    </div>

    <div class="box1">
      <div class="box2">
        <h3>Temperature</h3>
        <h4>Max: {{ settings.maxTemp }} °C</h4>
        <h4>Min: {{ settings.minTemp }} °C</h4>
      </div>

      <div class="box2">
        <h3>Humidity</h3>
        <h4>Max: {{ settings.maxHum }} %</h4>
        <h4>Min: {{ settings.minHum }} %</h4>
      </div>

      <div class="box2">
        <h3>Sound</h3>
        <h4>Max: {{ settings.maxNoise }} av</h4>
      </div>
    </div>
  </main>
</template>

<script setup>
import { useSettingsStore } from '@/stores/settings'

const settings = useSettingsStore()

console.log(settings.maxTemp)
</script>

<style>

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

.settings {
  height: 37px;
  width: 37px;
}

.logo {
  position: absolute;
  left: 50%;
  transform: translateX(-50%);
  width: 250px;
  height: auto;
}

.setting-box {
  width: 100%;
  max-width: 900px;
  background: #ffffff;
  margin-top: 5px;
}

.box1 {
  width: 100%;
  max-width: 940px;
  display: flex;
  gap: 20px;
  margin-top: 20px;
}

.box2 {
  flex: 1;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 15px;
  border-radius: 10px;
  background: #eeeeee
}

.box-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

</style>