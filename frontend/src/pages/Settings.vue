<template>
    <main class="home">
        <!--Top Nav Bar-->
        <nav class="topnav">
            <router-link to="/home">
                <img class="settings" src="/img/home.svg" alt="Home icon" />
            </router-link>
            <img class="logo" src="/img/HomeSafetyLogo.svg" alt="Home Safety System Logo" />
        </nav>

        <div class="setting-box">
            <h2 class="setting-header">Settings</h2>
        </div>

        <div class="box1">
            <div class="box2">
                <div class="box-header">
                    <h3>Temperature</h3>
                </div>
            </div>
        

            <div class="box2">
                <div class="box-header">
                    <h3>Humidity</h3>
                </div>
            </div>

            <div class="box2">
                <div class="box-header">
                    <h3>Sound</h3>
                </div>
            </div>
        </div>

        

    </main>
</template>

<script>
import { useSettingsStore, useAuthStore } from '@/stores/auth';
import { ref, onMounted, computed, watch } from 'vue';
import mqtt from 'mqtt';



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
  background: #eeeeee;
  box-shadow: 0 4px 4px rgba(0, 0, 1, 0.18);
  padding: 20px;
  border-radius: 10px;
  margin-top: 15px;
}

.setting-header {
  display: flex;
  align-items: center;
  gap: 10px;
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
  align-content: center;
  background: #eeeeee
}

.box-header {
  display: flex;
  align-items: center;
  gap: 10px;
}

</style>